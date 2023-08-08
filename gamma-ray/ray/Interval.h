#pragma once

#include <optional>

namespace gamma {
class Interval {
 public:
  Interval() = default;
  Interval(double min, double max);
  Interval(const Interval& a, const Interval& b);

  [[nodiscard]] static std::optional<Interval> overlap(const Interval& a, const Interval& b);

  [[nodiscard]] double size() const;

  [[nodiscard]] Interval expand(double delta) const;

  double min;
  double max;
};
}  // namespace gamma
