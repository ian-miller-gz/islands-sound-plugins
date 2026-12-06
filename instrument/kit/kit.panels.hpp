// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "kit.hpp"

namespace SOUND::PLUGINS::KIT {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Hat"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Clap"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Cymbal"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Cowbell"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Clave"), 2},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Conga"), 2},
  {PLUGIN::PANEL::VELOCITY, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Hat"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Clap"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Cymbal"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Cowbell"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Clave"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Conga"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Hat"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Clap"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Cymbal"), 1},
  {PLUGIN::PANEL::MIXER, 9},
  {PLUGIN::PANEL::VELOCITY, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::KIT
