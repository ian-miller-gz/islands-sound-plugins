// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "channel.hpp"

namespace {
using namespace SOUND::PLUGINS;

constexpr STRING::Hot ROW = "Out";
constexpr STRING::Hot UNCHANGED = "same";

auto listed() -> Vector<String> {
  Vector<String> run = {::UNCHANGED};
  for (Whole channel = 0; channel < CHANNEL::CHANNELS; ++channel)
    run.push_back(std::format("{}", channel + CHANNEL::FIRST));
  return run;
}

const Vector<String> labels = ::listed();

auto sane(void *instance, Whole index) -> Flag {
  return instance != nullptr && index == CHANNEL::OUT;
}

}  // namespace

auto SOUND::PLUGINS::CHANNEL::create(Whole rate, Whole channels) -> void * {
  if (rate == 0 || channels == 0) return nullptr;
  return new Renumber{};
}

void SOUND::PLUGINS::CHANNEL::destroy(void *instance) {
  delete static_cast<Renumber *>(instance);
}

auto SOUND::PLUGINS::CHANNEL::SURFACE::parameters(void *instance) -> Whole {
  return instance == nullptr ? 0 : PARAMETERS;
}

auto SOUND::PLUGINS::CHANNEL::SURFACE::name(void *instance, Whole index)
  -> String {
  return ::sane(instance, index) ? ::ROW : String();
}

auto SOUND::PLUGINS::CHANNEL::SURFACE::held(void *instance, Whole index)
  -> Float {
  if (!::sane(instance, index)) return SAME;
  return static_cast<const Renumber *>(instance)->out;
}

auto SOUND::PLUGINS::CHANNEL::SURFACE::reading(void *instance, Whole index)
  -> String {
  if (!::sane(instance, index)) return {};
  return ::labels[static_cast<Whole>(held(instance, index))];
}

auto SOUND::PLUGINS::CHANNEL::SURFACE::control(
  void *instance, Whole index, AUDIO::PLUGIN::Control &out) -> Flag {
  if (!::sane(instance, index)) return false;
  out = {
    .steps = CHANNELS,
    .labels = ::labels,
    .resting = SAME,
    .least = SAME,
    .most = static_cast<Float>(CHANNELS)};
  return true;
}
