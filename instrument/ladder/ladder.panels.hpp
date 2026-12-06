// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "ladder.hpp"

namespace SOUND::PLUGINS::LADDER {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::LFO, "Modulation"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator 1"), 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator 2"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator 3"), 5},
  {PLUGIN::PANEL::MIXER, 2},
  {PLUGIN::PANEL::FILTER, 5},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Filter Envelope"), 3},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::FILTER, 1},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::VOICING, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::LADDER
