// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "conga.hpp"

namespace SOUND::PLUGINS::CONGA {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Conga"), 3},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Conga"), 4},
  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::PITCH, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::CONGA
