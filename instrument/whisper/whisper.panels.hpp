// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "whisper.hpp"

namespace SOUND::PLUGINS::WHISPER {

inline constexpr PLUGIN::PANEL::Run PANELS[] = {
  {PLUGIN::PANEL::OUTPUT, 1},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Singer"), 4},
  {PLUGIN::PANEL::ENVELOPE, 4},
  {PLUGIN::PANEL::titled(PLUGIN::PANEL::OSCILLATOR, "Singer"), 6},
  {PLUGIN::PANEL::VOICING, 2},
  {PLUGIN::PANEL::OUTPUT, 1}};
static_assert(PLUGIN::PANEL::counted(PANELS) == PARAMETERS);

}  // namespace SOUND::PLUGINS::WHISPER
