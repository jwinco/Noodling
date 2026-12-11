// Writes every Kids Puck sound, and some babble, as WAV files into a folder,
// to listen to on a computer (previews/sounds/ holds them as MP3s).
//
//   g++ -std=c++17 -O2 -Ifirmware/lib/fx_core/src firmware/lib/fx_core/src/fx/sound.cpp \
//       tools/make-sound-samples.cpp -o make-sounds && ./make-sounds <folder>
#include <cstdio>
#include <vector>
#include <cstring>
#include "fx/sound.h"
static void wav(const char* path, const int16_t* d, size_t n) {
  FILE* f = fopen(path, "wb"); uint32_t r = fx::kSoundRate, br = r * 2, sz = n * 2, cs = 36 + sz; uint16_t one = 1, two = 2, bits = 16; uint32_t sixteen = 16;
  fwrite("RIFF",1,4,f); fwrite(&cs,4,1,f); fwrite("WAVEfmt ",1,8,f); fwrite(&sixteen,4,1,f); fwrite(&one,2,1,f); fwrite(&one,2,1,f);
  fwrite(&r,4,1,f); fwrite(&br,4,1,f); fwrite(&two,2,1,f); fwrite(&bits,2,1,f); fwrite("data",1,4,f); fwrite(&sz,4,1,f); fwrite(d,2,n,f); fclose(f);
}
int main(int, char** argv) {
  std::vector<int16_t> b(fx::soundMaxLength()), all;
  for (int i = 0; i < (int)fx::Sound::kCount; ++i) {
    size_t n = fx::renderSound((fx::Sound)i, 1.0f, 1, b.data(), b.size());
    char p[256]; snprintf(p, sizeof p, "%s/%02d-%s.wav", argv[1], i, fx::soundName((fx::Sound)i));
    for (char* c = p + strlen(argv[1]); *c; ++c) if (*c == ' ') *c = '-';
    wav(p, b.data(), n);
    all.insert(all.end(), b.begin(), b.begin() + n); all.insert(all.end(), 8000, 0);
  }
  size_t n = fx::renderBabble("hello Bjorn! hello Artemis! do you want to play?", 1.0f, b.data(), b.size());
  char p[256]; snprintf(p, sizeof p, "%s/babble.wav", argv[1]); wav(p, b.data(), n);
  all.insert(all.end(), b.begin(), b.begin() + n);
  snprintf(p, sizeof p, "%s/all.wav", argv[1]); wav(p, all.data(), all.size());
}
