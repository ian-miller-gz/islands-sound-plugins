// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "kick.hpp"

namespace SOUND::PLUGINS::KICK {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 5},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 5},
  {PLUGIN::PANEL::OUTPUT, 2},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::PITCH, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::KICK
