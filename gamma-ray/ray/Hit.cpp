#include "Hit.h"

#include <ray/Ray.h>

#include <glm/glm.hpp>

using namespace gamma;

Hit::Hit(
    const Ray& ray,
    double hitT,
    const Vec3& outwardNormal,
    const std::shared_ptr<Material>& material)
    : point(ray.at(hitT)),
      t(hitT),
      frontFace(dot(ray.direction(), outwardNormal) < 0),
      normal(frontFace ? outwardNormal : -outwardNormal),
      material(material) {
}