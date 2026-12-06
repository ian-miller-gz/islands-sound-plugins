// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tine.hpp"

namespace SOUND::PLUGINS::TINE {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Tine"), 1},
  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Tine"), 6},
  {PLUGIN::PANEL::ENVELOPE, 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::LFO, "Tremolo"), 3},
  {PLUGIN::PANEL::PITCH, 2},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Tine"), 1},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Tine"), 2},
  {PLUGIN::PANEL::VOICING, 1},
  {PLUGIN::PANEL::OUTPUT, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::TINE
