// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "drawbar.hpp"

namespace SOUND::PLUGINS::DRAWBAR {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Drawbars"), 9},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::PLAIN, "Percussion"), 4},
  {PLUGIN::PANEL::EFFECT, 5},
  {PLUGIN::PANEL::PITCH, 1},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::PLAIN, "Generator"), 4},
  {PLUGIN::PANEL::EFFECT, 1},
  {PLUGIN::PANEL::VELOCITY, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::DRAWBAR
