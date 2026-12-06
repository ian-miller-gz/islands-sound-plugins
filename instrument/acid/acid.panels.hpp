// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "acid.hpp"

namespace SOUND::PLUGINS::ACID {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 1},   {PLUGIN::PANEL::OSCILLATOR, 1},
  {PLUGIN::PANEL::FILTER, 4},  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::PITCH, 1},   {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::FILTER, 2},  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::VELOCITY, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::ACID
