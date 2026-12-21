#pragma once

// The choices in Settings for how the clock and menus look (Kids Puck
// update 13, from the Party Puck's update 44 and Molly's edition). Only
// plain data here, so Party can check a saved choice without the graphics
// library. Theme.h turns a choice into colours.
namespace os {

// Behind the clock and the menus. The light shows always stay on black.
struct Backdrop {
  const char* name;
  float hue;
  float sat;  // 0 with art < 0: plain black
  int art;    // a picture background (backdropRecipe), or -1
};

inline constexpr Backdrop kBackdrops[] = {
    {"Black", 0.0f, 0.0f, -1},      {"Midnight", 0.63f, 0.75f, -1}, {"Grape", 0.80f, 0.6f, -1},
    {"Ocean", 0.52f, 0.8f, -1},     {"Bubblegum", 0.92f, 0.6f, -1},  {"Leafy", 0.37f, 0.6f, -1},
    // Update 17: the kids' own pictures first ("Forest" the colour is now "Leafy", "Night Sky" the colour "Midnight").
    {"Rainbow", 0.9f, 0.0f, 20},
    {"Unicorn", 0.9f, 0.0f, 22},
    {"Fairy", 0.12f, 0.0f, 11},
    {"Butterfly", 0.58f, 0.0f, 7},
    {"Castle", 0.75f, 0.0f, 8},
    {"Mermaid Shell", 0.55f, 0.0f, 16},
    {"Kitten", 0.6f, 0.0f, 15},
    {"Puppy", 0.1f, 0.0f, 19},
    {"Owl", 0.08f, 0.0f, 18},
    {"Dinosaur", 0.3f, 0.0f, 10},
    {"Forest", 0.33f, 0.0f, 13},
    {"Night Sky", 0.63f, 0.0f, 17},
    {"Garbage Truck", 0.3f, 0.0f, 14},
    {"Fire Engine", 0.0f, 0.0f, 12},
    {"Digger", 0.12f, 0.0f, 9},
    {"Rocket", 0.05f, 0.0f, 21},

    {"Moon", 0.6f, 0.0f, 0},        {"Jellyfish", 0.8f, 0.0f, 1},    {"Moon Jelly", 0.55f, 0.0f, 2},
    {"Ornament", 0.98f, 0.0f, 3},   {"Disco Ball", 0.75f, 0.0f, 4},  {"Crystal Egg", 0.7f, 0.0f, 5},
    {"Fireplace", 0.06f, 0.0f, 6},
};
constexpr int kBackdropCount = static_cast<int>(sizeof(kBackdrops) / sizeof(kBackdrops[0]));
constexpr int kDefaultBackdrop = 0;

// The colour of the menus' titles, the clock's words and its time. Rainbow
// is the classic look (hue < 0).
struct Palette {
  const char* name;
  float hue;
  float sat;
};

inline constexpr Palette kPalettes[] = {
    {"Rainbow", -1.0f, 0.0f}, {"Pink", 0.92f, 0.55f},   {"Sky Blue", 0.56f, 0.6f}, {"Mint", 0.42f, 0.5f},
    {"Purple", 0.77f, 0.5f},  {"Orange", 0.07f, 0.75f}, {"Teal", 0.48f, 0.75f},    {"Gold", 0.11f, 0.7f},
};
constexpr int kPaletteCount = static_cast<int>(sizeof(kPalettes) / sizeof(kPalettes[0]));

}  // namespace os
