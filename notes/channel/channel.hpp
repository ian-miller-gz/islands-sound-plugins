// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../../plugin.hpp"

namespace SOUND::PLUGINS::CHANNEL {

constexpr Whole OUT = 0;
constexpr Whole PARAMETERS = 1;
constexpr Float SAME = 0.0f;
constexpr Whole CHANNELS = AUDIO::PLUGIN::Event::CHANNELS;
constexpr Whole FIRST = 1;

struct Renumber {
  Float out = SAME;
};

auto create(Whole rate, Whole channels) -> void *;
void destroy(void *instance);

namespace SURFACE {
auto parameters(void *instance) -> Whole;
auto name(void *instance, Whole index) -> String;
auto reading(void *instance, Whole index) -> String;
auto held(void *instance, Whole index) -> Float;
auto control(void *instance, Whole index, AUDIO::PLUGIN::Control &out) -> Flag;
}  // namespace SURFACE

}  // namespace SOUND::PLUGINS::CHANNEL
