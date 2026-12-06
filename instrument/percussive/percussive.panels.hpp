// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "percussive.hpp"

namespace SOUND::PLUGINS::PERCUSSIVE {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Closed"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Open"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 2},
  {PLUGIN::PANEL::OUTPUT, 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Closed"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Open"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Closed"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Open"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Closed"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Open"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Closed"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Open"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 1},
  {PLUGIN::PANEL::VELOCITY, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::PERCUSSIVE
