// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "choir.hpp"

namespace SOUND::PLUGINS::CHOIR {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Singer"), 4},
  {PLUGIN::PANEL::VOICING, 3},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Singer"), 1},
  {PLUGIN::PANEL::LFO, 2},
  {PLUGIN::PANEL::EFFECT, 2},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Singer"), 3},
  {PLUGIN::PANEL::LFO, 1},
  {PLUGIN::PANEL::VOICING, 2},
  {PLUGIN::PANEL::EFFECT, 2},
  {PLUGIN::PANEL::VOICING, 2}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::CHOIR
