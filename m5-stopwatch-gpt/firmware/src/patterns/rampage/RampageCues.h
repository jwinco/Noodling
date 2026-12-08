// How the Santa Rampage's swarm cues look (fx::Cue::HoHoHo and on): drawn
// over whatever is showing, as App::drawSwarmCue draws the Swarm's own.
#pragma once

#include <M5GFX.h>

struct PartyInfo;

namespace rampage {

void drawCue(M5Canvas& canvas, const PartyInfo& info);

}  // namespace rampage
