// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "rhythm.hpp"

namespace SOUND::PLUGINS::RHYTHM {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::PLAIN, "Pattern"), 4},
  {PLUGIN::PANEL::MIXER, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::PLAIN, "Pattern"), 2},
  {PLUGIN::PANEL::VELOCITY, 2},
  {PLUGIN::PANEL::MIXER, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::PLAIN, "Pattern"), 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::RHYTHM
