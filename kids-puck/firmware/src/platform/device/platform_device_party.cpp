// The radios and the clock on the real watch: ESP-NOW for the crew, Bluetooth
// LE for the phone page, Wi-Fi and HTTPS for flights. Built only by the
// `stopwatch` environment. None of this has run on a watch yet.
#include <HTTPClient.h>
#include <M5Unified.h>
#include <NimBLEDevice.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <esp_mac.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <sys/time.h>

#include <cstring>
#include <ctime>

#include "fx/crew.h"
#include "platform/Platform.h"

namespace {

// ------------------------------------------------------------------ Wi-Fi ---
// ESP-NOW and Wi-Fi share the radio, and each can be wanted on its own.
bool crewOn = false;
bool wifiWanted = false;
constexpr uint8_t kCrewChannel = 1;

// The radio fixes below are the Party Puck's updates 37, 38 and 40, brought
// over in Kids Puck update 8. With all three, two Party Pucks hear each
// other (confirmed on real watches); without them the kids' watches never
// would have.

// Puts the crew radio on the crew's channel, unless Wi-Fi is wanted for
// flights (then the crew follows the network's channel).
void keepCrewChannel() {
  if (!crewOn || wifiWanted) return;
  uint8_t primary = 0;
  wifi_second_chan_t second = WIFI_SECOND_CHAN_NONE;
  if (esp_wifi_get_channel(&primary, &second) == ESP_OK && primary == kCrewChannel) return;
  if (WiFi.status() == WL_CONNECTED) WiFi.disconnect();
  esp_wifi_set_channel(kCrewChannel, WIFI_SECOND_CHAN_NONE);
}

// Keeps the radio listening. Arduino switches Wi-Fi power saving on each time
// the radio starts, and on this chip power saving goes on even with no
// network joined, so the radio dozes and misses the other watches while
// still sending its own messages. With Bluetooth on the chip refuses "never
// doze", so ESP-NOW is then told to stay awake for its whole wake window.
bool awake = false;
void keepListening() {
  if (!WiFi.STA.started()) return;
  wifi_ps_type_t ps = WIFI_PS_MIN_MODEM;
  if (esp_wifi_get_ps(&ps) == ESP_OK && ps == WIFI_PS_NONE) {
    awake = true;
    return;
  }
  awake = esp_wifi_set_ps(WIFI_PS_NONE) == ESP_OK;
  if (!awake && crewOn) {
    esp_wifi_connectionless_module_set_wake_interval(100);
    esp_now_set_wake_window(65535);
  }
}

void radioUpdate() {
  if (crewOn || wifiWanted) {
    if (WiFi.getMode() != WIFI_STA) {
      WiFi.persistent(false);  // never keep a network in flash to rejoin later
      WiFi.setSleep(false);    // so Arduino doesn't turn power saving on at start
      WiFi.mode(WIFI_STA);
      // ESP-NOW and the channel need the radio started; it takes a moment.
      for (int i = 0; i < 50 && !WiFi.STA.started(); ++i) delay(10);
    }
    keepListening();
    keepCrewChannel();
  } else if (WiFi.getMode() != WIFI_OFF) {
    WiFi.mode(WIFI_OFF);
    awake = false;
  }
}

// ---------------------------------------------------------------- the crew ---
struct Packet {
  uint8_t data[fx::kCrewPacketMax];
  size_t size;
  uint8_t from[6];
  int rssi;
};
constexpr int kPackets = 16;
Packet packets[kPackets];
int packetHead = 0, packetCount = 0;
uint32_t sendErrors = 0, droppedPackets = 0;  // update 39: for the Puck log
portMUX_TYPE packetLock = portMUX_INITIALIZER_UNLOCKED;
const uint8_t kBroadcast[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
uint32_t lastChannelCheck = 0;

// Runs on the Wi-Fi task, so it only copies the packet and returns.
void onCrewPacket(const esp_now_recv_info_t* info, const uint8_t* data, int length) {
  if (length <= 0 || length > static_cast<int>(sizeof(Packet::data))) return;
  portENTER_CRITICAL(&packetLock);
  Packet& p = packets[(packetHead + packetCount) % kPackets];
  std::memcpy(p.data, data, length);
  p.size = static_cast<size_t>(length);
  std::memcpy(p.from, info->src_addr, 6);
  p.rssi = info->rx_ctrl != nullptr ? info->rx_ctrl->rssi : -100;
  if (packetCount < kPackets) {
    ++packetCount;
  } else {
    packetHead = (packetHead + 1) % kPackets;  // the oldest makes way
    ++droppedPackets;
  }
  portEXIT_CRITICAL(&packetLock);
}

// ------------------------------------------------------------ phone link ---
// The Nordic UART service: the phone writes to RX and is notified on TX.
const char* const kUartService = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E";
const char* const kUartRx = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E";
const char* const kUartTx = "6E400003-B5A3-F393-E0A9-E50E24DCCA9E";

NimBLECharacteristic* uartTx = nullptr;
bool phoneUp = false;
constexpr size_t kPhoneBuffer = 4096;
char phoneBuffer[kPhoneBuffer];
size_t phoneHead = 0, phoneCount = 0;
portMUX_TYPE phoneLock = portMUX_INITIALIZER_UNLOCKED;

class PhoneServer : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer*, NimBLEConnInfo&) override { phoneUp = true; }
  void onDisconnect(NimBLEServer*, NimBLEConnInfo&, int) override {
    phoneUp = false;
    NimBLEDevice::startAdvertising();
  }
};

class PhoneWrites : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic* c, NimBLEConnInfo&) override {
    const std::string value = c->getValue();
    portENTER_CRITICAL(&phoneLock);
    for (char ch : value) {
      if (phoneCount == kPhoneBuffer) break;
      phoneBuffer[(phoneHead + phoneCount) % kPhoneBuffer] = ch;
      ++phoneCount;
    }
    portEXIT_CRITICAL(&phoneLock);
  }
};

// -------------------------------------------------------------- fetching ---
constexpr size_t kFetchMax = 48 * 1024;
char* fetchBuffer = nullptr;
size_t fetchLength = 0;
char fetchUrl[256];
volatile platform::FetchState fetchNow = platform::FetchState::Idle;

void runFetch(void*) {
  WiFiClientSecure tls;
  // The flight feed is public and read-only, so the certificate is not
  // checked: that saves carrying a store of certificates on the watch.
  tls.setInsecure();
  HTTPClient http;
  http.setTimeout(8000);
  bool ok = false;
  if (http.begin(tls, fetchUrl)) {
    const int code = http.GET();
    if (code == 200) {
      WiFiClient* stream = http.getStreamPtr();
      fetchLength = 0;
      const uint32_t start = millis();
      while ((http.connected() || stream->available()) && fetchLength < kFetchMax - 1 && millis() - start < 10000) {
        const int n = stream->readBytes(fetchBuffer + fetchLength, kFetchMax - 1 - fetchLength);
        if (n <= 0) {
          if (!http.connected()) break;
          vTaskDelay(pdMS_TO_TICKS(10));
          continue;
        }
        fetchLength += static_cast<size_t>(n);
      }
      fetchBuffer[fetchLength] = '\0';
      ok = fetchLength > 0;
    }
    http.end();
  }
  fetchNow = ok ? platform::FetchState::Done : platform::FetchState::Failed;
  vTaskDelete(nullptr);
}

// ----------------------------------------------------------------- clock ---
bool clockKnown = false;

}  // namespace

namespace platform {

bool crewStart() {
  if (crewOn) return true;
  crewOn = true;
  radioUpdate();
  if (esp_now_init() != ESP_OK) {
    crewOn = false;
    radioUpdate();
    return false;
  }
  esp_now_register_recv_cb(onCrewPacket);
  keepListening();
  esp_now_peer_info_t peer = {};
  std::memcpy(peer.peer_addr, kBroadcast, 6);
  peer.channel = 0;  // whatever channel the radio is on
  peer.ifidx = WIFI_IF_STA;
  esp_now_add_peer(&peer);
  return true;
}

void crewStop() {
  if (!crewOn) return;
  esp_now_deinit();
  crewOn = false;
  radioUpdate();
}

void crewId(uint8_t id[6]) { esp_read_mac(id, ESP_MAC_WIFI_STA); }

void crewSend(const uint8_t* data, size_t size) {
  if (!crewOn) return;
  // About once a second: check nothing has moved the radio off the channel
  // or let it doze.
  if (millis() - lastChannelCheck >= 1000) {
    lastChannelCheck = millis();
    keepListening();
    keepCrewChannel();
  }
  if (esp_now_send(kBroadcast, data, size) != ESP_OK) ++sendErrors;
}

void crewStats(uint32_t* errors, uint32_t* dropped, int* channel) {
  *errors = sendErrors, *dropped = droppedPackets;
  uint8_t primary = 0;
  wifi_second_chan_t second;
  *channel = crewOn && esp_wifi_get_channel(&primary, &second) == ESP_OK ? primary : 0;
}

size_t crewReceive(uint8_t* data, size_t size, uint8_t from[6], int* rssi) {
  size_t n = 0;
  portENTER_CRITICAL(&packetLock);
  if (packetCount > 0) {
    const Packet& p = packets[packetHead];
    n = p.size < size ? p.size : size;
    std::memcpy(data, p.data, n);
    std::memcpy(from, p.from, 6);
    *rssi = p.rssi;
    packetHead = (packetHead + 1) % kPackets;
    --packetCount;
  }
  portEXIT_CRITICAL(&packetLock);
  return n;
}

void phoneStart(const char* deviceName) {
  NimBLEDevice::init(deviceName);
  NimBLEServer* server = NimBLEDevice::createServer();
  server->setCallbacks(new PhoneServer());
  NimBLEService* service = server->createService(kUartService);
  uartTx = service->createCharacteristic(kUartTx, NIMBLE_PROPERTY::NOTIFY);
  NimBLECharacteristic* rx =
      service->createCharacteristic(kUartRx, NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR);
  rx->setCallbacks(new PhoneWrites());
  service->start();
  NimBLEAdvertising* adv = NimBLEDevice::getAdvertising();
  adv->setName(deviceName);
  adv->addServiceUUID(kUartService);
  adv->enableScanResponse(true);
  adv->start();
}

void phoneRename(const char* deviceName) {
  if (!NimBLEDevice::isInitialized()) return;
  NimBLEDevice::setDeviceName(deviceName);
  NimBLEAdvertising* adv = NimBLEDevice::getAdvertising();
  const bool wasOn = adv->isAdvertising();
  if (wasOn) adv->stop();
  adv->setName(deviceName);
  // While a phone is connected the watch doesn't advertise; it starts again
  // with the new name once the phone lets go.
  if (wasOn) adv->start();
}

void phoneStop() {
  NimBLEDevice::deinit(true);
  uartTx = nullptr;
  phoneUp = false;
}

bool phoneConnected() { return phoneUp; }

size_t phoneRead(char* data, size_t size) {
  size_t n = 0;
  portENTER_CRITICAL(&phoneLock);
  while (n < size && phoneCount > 0) {
    data[n++] = phoneBuffer[phoneHead];
    phoneHead = (phoneHead + 1) % kPhoneBuffer;
    --phoneCount;
  }
  portEXIT_CRITICAL(&phoneLock);
  return n;
}

void phoneWrite(const char* line) {
  if (!phoneUp || uartTx == nullptr) return;
  // Update 24: each piece is sent with its own copy. Before, the pieces were
  // put in the characteristic one after another with setValue() and notify(),
  // but NimBLE sends that kind of notify later, reading the value then: by
  // that time later pieces had replaced it, so most of a reply never reached
  // the phone ("No answer from the watch"). Pieces are as big as the link
  // allows (20 bytes on the oldest phones), and a piece the stack has no room
  // for yet is tried again for up to half a second.
  NimBLEServer* server = NimBLEDevice::getServer();
  if (server == nullptr) return;
  const std::vector<uint16_t> peers = server->getPeerDevices();
  if (peers.empty()) return;
  const uint16_t handle = peers.front();
  const uint16_t mtu = server->getPeerMTU(handle);
  size_t piece = mtu > 23 ? mtu - 3 : 20;
  if (piece > 180) piece = 180;
  auto sendPiece = [&](const char* data, size_t n) {
    for (int tries = 0; tries < 100; ++tries) {
      if (!phoneUp) return false;
      if (uartTx->notify(reinterpret_cast<const uint8_t*>(data), n, handle)) return true;
      delay(5);
    }
    return false;
  };
  const size_t length = std::strlen(line);
  for (size_t at = 0; at < length; at += piece) {
    const size_t n = length - at < piece ? length - at : piece;
    if (!sendPiece(line + at, n)) return;
  }
  sendPiece("\n", 1);
}

void wifiStart(const char* ssid, const char* password) {
  if (wifiWanted) return;
  wifiWanted = true;
  radioUpdate();
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);
}

void wifiStop() {
  if (!wifiWanted) return;
  wifiWanted = false;
  WiFi.setAutoReconnect(false);
  WiFi.disconnect();
  radioUpdate();  // and crewSend keeps checking until the channel is back
}

bool wifiConnected() { return wifiWanted && WiFi.status() == WL_CONNECTED; }

bool fetchStart(const char* url) {
  if (fetchNow == FetchState::Busy || !wifiConnected()) return false;
  if (fetchBuffer == nullptr) {
    fetchBuffer = static_cast<char*>(heap_caps_malloc(kFetchMax, MALLOC_CAP_SPIRAM));
    if (fetchBuffer == nullptr) return false;
  }
  std::strncpy(fetchUrl, url, sizeof(fetchUrl) - 1);
  fetchUrl[sizeof(fetchUrl) - 1] = '\0';
  fetchLength = 0;
  fetchNow = FetchState::Busy;
  if (xTaskCreate(runFetch, "fetch", 8192, nullptr, 1, nullptr) != pdPASS) {
    fetchNow = FetchState::Failed;
    return false;
  }
  return true;
}

FetchState fetchState() { return fetchNow; }

const char* fetchResult(size_t* length) {
  *length = fetchNow == FetchState::Done ? fetchLength : 0;
  return fetchBuffer != nullptr ? fetchBuffer : "";
}

bool clockNow(int64_t* utcSeconds) {
  // Update 38: once, say in the Puck log whether the clock chip is there
  // and whether it kept the time through the last power-off.
  static bool told = false;
  if (!told) {
    told = true;
    if (!M5.Rtc.isEnabled()) {
      trail("clock chip: not found");
    } else {
      const auto d = M5.Rtc.getDateTime();
      trail("clock chip: %04d-%02d-%02d %02d:%02d", d.date.year, d.date.month, d.date.date, d.time.hours,
            d.time.minutes);
    }
  }
  if (!clockKnown && M5.Rtc.isEnabled()) {
    // The clock chip keeps UTC; a year before 2025 means it was never set.
    const auto dt = M5.Rtc.getDateTime();
    if (dt.date.year >= 2025) {
      std::tm t = {};
      t.tm_year = dt.date.year - 1900;
      t.tm_mon = dt.date.month - 1;
      t.tm_mday = dt.date.date;
      t.tm_hour = dt.time.hours;
      t.tm_min = dt.time.minutes;
      t.tm_sec = dt.time.seconds;
      setenv("TZ", "UTC0", 1);
      tzset();
      const timeval tv = {mktime(&t), 0};
      settimeofday(&tv, nullptr);
      clockKnown = true;
    }
  }
  if (!clockKnown) return false;
  timeval tv;
  gettimeofday(&tv, nullptr);
  *utcSeconds = tv.tv_sec;
  return true;
}

void clockSet(int64_t utcSeconds) {
  const timeval tv = {static_cast<time_t>(utcSeconds), 0};
  settimeofday(&tv, nullptr);
  clockKnown = true;
  if (M5.Rtc.isEnabled()) {
    const time_t t = static_cast<time_t>(utcSeconds);
    std::tm utc;
    gmtime_r(&t, &utc);
    M5.Rtc.setDateTime(&utc);
  }
}

int batteryPercent(bool* charging) {
  *charging = M5.Power.isCharging() == m5::Power_Class::is_charging_t::is_charging;
  const int level = M5.Power.getBatteryLevel();
  return level >= 0 && level <= 100 ? level : -1;
}

int batteryMilliVolts() {
  const int mv = M5.Power.getBatteryVoltage();
  return mv > 2500 && mv < 5000 ? mv : 0;
}

void setFastCharge(bool on) {
  auto& pm1 = M5.Power.M5pm1;
  const auto pin = m5::M5PM1_Class::gpio3;
  pm1.setGPIOFunction(pin, m5::M5PM1_Class::gpio);
  if (on) {
    pm1.setGPIODrive(pin, m5::M5PM1_Class::push_pull);
    pm1.setGPIOOutput(pin, false);
    pm1.setGPIOMode(pin, m5::M5PM1_Class::output);
  } else {
    pm1.setGPIOMode(pin, m5::M5PM1_Class::input);
    pm1.setGPIOPull(pin, m5::M5PM1_Class::pull_none);
  }
  logf("charge current %s", on ? "425 mA (fast)" : "185 mA");
}

}  // namespace platform
