#include "Interval.h"

using namespace gamma;

Interval::Interval(double min, double max) : min(min), max(max) {
}

Interval::Interval(const Interval& a, const Interval& b)
    : min(std::min(a.min, b.min)), max(std::max(a.max, b.max)) {
}

std::optional<Interval> Interval::overlap(const Interval& a, const Interval& b) {
  const double lb = std::max(a.min, b.min);
  const double ub = std::min(a.max, b.max);
  if (lb <= ub) {
    return Interval(lb, ub);
  }
  return std::nullopt;
}

double Interval::size() const {
  return max - min;
}

Interval Interval::expand(double delta) const {
  const double padding = delta / 2;
  return {min - padding, max + padding};
}
