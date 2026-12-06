// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "clap.hpp"

namespace SOUND::PLUGINS::CLAP {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Clap"), 3},
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::DRUM, "Clap"), 5},
  {PLUGIN::PANEL::VELOCITY, 2}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::CLAP
