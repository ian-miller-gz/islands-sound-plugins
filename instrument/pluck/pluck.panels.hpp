// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "pluck.hpp"

namespace SOUND::PLUGINS::PLUCK {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::PITCH, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "String"), 3},
  {PLUGIN::PANEL::ENVELOPE, 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::EFFECT, "Body"), 2},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "String"), 2},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::PITCH, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::PLUCK
