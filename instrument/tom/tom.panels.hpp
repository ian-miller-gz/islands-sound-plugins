// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tom.hpp"

namespace SOUND::PLUGINS::TOM {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 4},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Tom"), 3},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::PITCH, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::TOM
