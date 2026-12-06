// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "snare.hpp"

namespace SOUND::PLUGINS::SNARE {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 4},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 4},
  {PLUGIN::PANEL::VELOCITY, 2}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::SNARE
