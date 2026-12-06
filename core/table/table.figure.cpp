// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <cstdio>

#include "table.hpp"

auto SOUND::PLUGINS::CORE::TABLE::figure(
  Float value, Flag whole, STRING::Hot unit) -> String {
  const Flag split = std::fabs(value) < FEW && value != std::round(value);
  const char *shape = !whole ? "%.2f%s" : split ? "%.1f%s" : "%.0f%s";
  char buffer[DIGITS];
  std::snprintf(
    buffer, sizeof(buffer), shape, static_cast<double>(value), unit);
  return buffer;
}
