// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "pads.hpp"

namespace SOUND::PLUGINS::PADS {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Kick"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Snare"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "High"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Mid"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Low"), 7},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Floor"), 7},
  {PLUGIN::PANEL::MIXER, 6}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::PADS
