#pragma once

// The choices in Settings for how the menus and the clock look (update 44).
// Only plain data here, so Party can check a saved choice without the
// graphics library. Theme.h turns a choice into colours.
namespace os {

// Behind the menus and the clock. The light shows always stay on black.
struct Backdrop {
  const char* name;
  float hue;
  float sat;  // 0 with art < 0: plain black
  int art;    // Molly's edition: a living art background (backdropRecipe), or -1
};

inline constexpr Backdrop kBackdrops[] = {
    {"Black", 0.0f, 0.0f, -1},     {"Midnight", 0.63f, 0.75f, -1}, {"Plum", 0.82f, 0.6f, -1},
    {"Teal", 0.48f, 0.8f, -1},     {"Wine", 0.97f, 0.7f, -1},      {"Forest", 0.37f, 0.6f, -1},
#ifdef TOTEM_MOLLY
    {"Moon", 0.6f, 0.0f, 0},       {"Teal Slate", 0.48f, 0.0f, 1}, {"Orchid Petal", 0.85f, 0.0f, 2},
    {"Rose Petal", 0.95f, 0.0f, 3},
#endif
};
constexpr int kBackdropCount = static_cast<int>(sizeof(kBackdrops) / sizeof(kBackdrops[0]));
#ifdef TOTEM_MOLLY
constexpr int kDefaultBackdrop = 6;  // Molly starts on the Moon
#else
constexpr int kDefaultBackdrop = 0;
#endif

// Molly's edition: the colour the menus, titles and clock are drawn in.
// Everyone else keeps the classic look (hue < 0).
struct Palette {
  const char* name;
  float hue;
  float sat;
};

inline constexpr Palette kPalettes[] = {
#ifdef TOTEM_MOLLY
    {"Teal", 0.48f, 0.75f},     {"Moonlight", 0.60f, 0.2f}, {"Rose", 0.95f, 0.55f},
    {"Lavender", 0.76f, 0.45f}, {"Sea Glass", 0.43f, 0.4f}, {"Gold", 0.11f, 0.7f},
#else
    {"Classic", -1.0f, 0.0f},
#endif
};
constexpr int kPaletteCount = static_cast<int>(sizeof(kPalettes) / sizeof(kPalettes[0]));

}  // namespace os
