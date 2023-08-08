#pragma once

#include <ray/Interval.h>

#include <array>

#include "Vec.h"

namespace gamma {
class Ray;

class AABB {
 public:
  AABB() = default;
  AABB(const Interval& ix, const Interval& iy, const Interval& iz);
  AABB(const Point3& a, const Point3& b);
  AABB(const AABB& boxA, const AABB& boxB);

  [[nodiscard]] bool hit(const Ray& ray, Interval ray_t) const;

  Interval x() const;
  Interval y() const;
  Interval z() const;

 private:
  std::array<Interval, 3> m_intervals;
};
}  // namespace gamma
