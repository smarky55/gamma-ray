#pragma once

#include <entity/Entity.h>
#include <ray/Hit.h>

#include <optional>

namespace gamma {
class Sphere : public Entity {
 public:
  Sphere(const Point3& centre, double radius, const std::shared_ptr<Material>& material);

  [[nodiscard]] std::optional<Hit> hit(const Ray& ray, const Interval& tInterval) const override;
  [[nodiscard]] AABB boundingBox() const override;

private:
  Point3 m_centre;
  double m_radius;
  std::shared_ptr<Material> m_material;
  AABB m_boundingBox;
};
}  // namespace gamma
