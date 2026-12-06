// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "hat.hpp"

namespace SOUND::PLUGINS::HAT {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Hat"), 4},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Hat"), 3},
  {PLUGIN::PANEL::VELOCITY, 2}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::HAT
