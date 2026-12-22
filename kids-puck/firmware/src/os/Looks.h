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
    // Update 22 (the owner): Fairy, Kitten, Puppy, Dinosaur, Owl, Castle, Forest and Night Sky
    // taken out; one of each pet added.
    {"Rainbow", 0.9f, 0.0f, 4},
    {"Unicorn", 0.9f, 0.0f, 6},
    {"Butterfly", 0.58f, 0.0f, 1},
    {"Mermaid Shell", 0.55f, 0.0f, 3},
    {"Dusty", 0.8f, 0.0f, 9},
    {"Paws", 0.08f, 0.0f, 10},
    {"Lady", 0.07f, 0.0f, 11},
    {"Timber", 0.0f, 0.0f, 12},
    {"Woodies", 0.33f, 0.0f, 13},
    {"Garbage Truck", 0.3f, 0.0f, 8},
    {"Fire Engine", 0.0f, 0.0f, 7},
    {"Digger", 0.12f, 0.0f, 2},
    {"Rocket", 0.05f, 0.0f, 5},
    // Update 22: the Moon is the one Party Puck picture kept.
    {"Moon", 0.6f, 0.0f, 0},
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
