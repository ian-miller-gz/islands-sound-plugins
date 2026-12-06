// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "wavetable.hpp"

namespace SOUND::PLUGINS::WAVETABLE {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator 1"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator 2"), 4},
  {PLUGIN::PANEL::MIXER, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::LFO, "Motion"), 2},
  {PLUGIN::PANEL::LFO, 3},
  {PLUGIN::PANEL::FILTER, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Filter Envelope"), 4},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::PITCH, 1},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::VOICING, 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Warp"), 2},
  {PLUGIN::PANEL::VOICING, 1},
  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::LFO, "Motion"), 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::WAVETABLE
