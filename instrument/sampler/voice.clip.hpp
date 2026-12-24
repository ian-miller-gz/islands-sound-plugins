// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <deque>
#include <threads.hpp>

#include "../../../inventory.hpp"

namespace SOUND::PLUGINS::SAMPLER {

struct Clip {
  String name;
  Whole stock = 0;
  Samples lanes;
  THREADS::Shared<Flag> stands{false};
  Float ratio = 1;
};

using Clips = std::deque<Clip>;

void supply(void *instance);
auto sounded(const Clip &clip) -> const Vector<Vector<Float>> &;
auto frames(const Clip &clip) -> Whole;

}  // namespace SOUND::PLUGINS::SAMPLER
