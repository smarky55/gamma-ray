#pragma once

#include <memory>
#include <Vec.h>

namespace gamma {
class Ray;
class Material;

class Hit {
public:
  Hit(const Ray& ray, double hitT, const Vec3& outwardNormal, const std::shared_ptr<Material>& material);

  Point3 point;
  double t;
  bool frontFace;
  Vec3 normal;
  std::shared_ptr<Material> material;
};
}  // namespace gamma
