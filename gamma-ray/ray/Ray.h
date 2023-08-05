#pragma once

#include <Vec.h>

namespace gamma {
class Ray {
 public:
  Ray() = default;
  Ray(const Point3& origin, const Vec3& direction);

  [[nodiscard]] Point3 origin() const;

  [[nodiscard]] Vec3 direction() const;

  [[nodiscard]] Point3 at(double t) const;

private:
  Point3 m_origin;
  Vec3 m_direction;
};
}  // namespace gamma
