// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "chip.hpp"

namespace SOUND::PLUGINS::CHIP {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Pulse 1"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Pulse 2"), 5},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Triangle"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Noise"), 5},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::LFO, "Arpeggio"), 3},
  {PLUGIN::PANEL::PITCH, 2},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::LFO, 3},
  {PLUGIN::PANEL::PITCH, 3}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::CHIP
