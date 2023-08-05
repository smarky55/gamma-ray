#pragma once

#include <glm/glm.hpp>

namespace gamma {
using Colour = glm::dvec3;
using Vec3 = glm::dvec3;
using Point3 = glm::dvec3;

static Vec3 reflect(const Vec3& in, const Vec3& normal) {
  return in - 2 * glm::dot(in, normal) * normal;
}
}
