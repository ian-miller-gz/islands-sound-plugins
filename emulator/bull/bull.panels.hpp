// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "bull.hpp"

namespace SOUND::PLUGINS::BULL {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::PLAIN, "Preset"), 1},
  {PLUGIN::PANEL::PITCH, 4},
  {PLUGIN::PANEL::OSCILLATOR, 4},
  {PLUGIN::PANEL::FILTER, 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::ENVELOPE, "Filter Envelope"), 2},
  {PLUGIN::PANEL::ENVELOPE, 3},
  {PLUGIN::PANEL::OUTPUT, 2},
  {PLUGIN::PANEL::VELOCITY, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::BULL
