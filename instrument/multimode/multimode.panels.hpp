// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "multimode.hpp"

namespace SOUND::PLUGINS::MULTIMODE {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator 1"), 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Oscillator 2"), 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Pulse"), 3},
  {PLUGIN::PANEL::LFO, 3},
  {PLUGIN::PANEL::FILTER, 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Filter Envelope"), 3},
  {PLUGIN::PANEL::ENVELOPE, 3},
  {PLUGIN::PANEL::VOICING, 3},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::VOICING, 1},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::VOICING, 2}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::MULTIMODE
