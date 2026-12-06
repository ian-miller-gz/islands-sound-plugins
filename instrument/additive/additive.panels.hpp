// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "additive.hpp"

namespace SOUND::PLUGINS::ADDITIVE {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Harmonics"), 8},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Partials"), 7},
  {PLUGIN::PANEL::FILTER, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Filter Envelope"), 2},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::LFO, 4},
  {PLUGIN::PANEL::PITCH, 3}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::ADDITIVE
