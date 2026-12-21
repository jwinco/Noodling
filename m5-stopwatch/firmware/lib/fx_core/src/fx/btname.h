#pragma once

#include <cstddef>
#include <cstdint>

namespace fx {

// The watch's Bluetooth name (update 50), what a phone lists when it looks
// for it: the brand prefix ("Puck " or "TAP "), then the name chosen on the
// phone page if there is one, else the name typed on the watch if it isn't
// the default, else a code from the chip's radio address ("Puck 3F7A"), so
// that no two are alike. Each part is kept to what a phone can show.
constexpr size_t kMaxBluetoothName = 16;  // after the prefix

// Cleans a name typed on the phone page: printable ASCII, spaces kept
// single, at most kMaxBluetoothName characters. Empty means none.
void cleanBluetoothName(const char* text, char* out, size_t size);

// Writes the name: `prefix` then `chosen`, `typed` (unless it is "" or
// `defaultName`) or four hex digits from the last two bytes of `id`.
void bluetoothName(const char* prefix, const char* chosen, const char* typed, const char* defaultName,
                   const uint8_t id[6], char* out, size_t size);

}  // namespace fx
