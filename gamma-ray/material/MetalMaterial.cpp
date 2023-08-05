#include "MetalMaterial.h"

#include <ray/Hit.h>

#include "Util.h"

using namespace gamma;

MetalMaterial::MetalMaterial(const Colour& albedo, double roughness) : m_albedo(albedo), m_roughness(roughness) {
}

std::optional<Scatter> MetalMaterial::scatter(const Ray& inRay, const Hit& hit) const {
  const Vec3 reflected = reflect(glm::normalize(inRay.direction()), hit.normal) + m_roughness * Util::randomInUnitSphere();
  if (glm::dot(reflected, hit.normal) > 0) {
    return Scatter{Ray{hit.point, reflected}, m_albedo};
  }
  return std::nullopt;
}
