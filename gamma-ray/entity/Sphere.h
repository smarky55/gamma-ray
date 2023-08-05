#pragma once

#include <entity/Entity.h>
#include <ray/Hit.h>

#include <optional>

namespace gamma {
class Sphere : public Entity {
 public:
  Sphere(const Point3& centre, double radius);

  [[nodiscard]] std::optional<Hit> hit(const Ray& ray, double minT, double maxT) const override;

private:
  Point3 m_centre;
  double m_radius;
};
}  // namespace gamma
