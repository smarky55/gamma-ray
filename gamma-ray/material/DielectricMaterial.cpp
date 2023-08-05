#include "DielectricMaterial.h"

#include <Util.h>
#include <ray/Hit.h>

using namespace gamma;

DielectricMaterial::DielectricMaterial(double refractiveIndex)
    : m_refractiveIndex(refractiveIndex) {
}

namespace {
// Schlick approximation of reflectivity
double reflectance(double cosine, double refractionRatio) {
  double r0 = (1 - refractionRatio) / (1 + refractionRatio);
  r0 *= r0;
  return r0 + (1 - r0) * std::pow(1 - cosine, 5);
}
}  // namespace

std::optional<Scatter> DielectricMaterial::scatter(const Ray& inRay, const Hit& hit) const {
  constexpr Colour attenuation(1.0, 1.0, 1.0);

  const double refractionRatio = hit.frontFace ? 1.0 / m_refractiveIndex : m_refractiveIndex;
  const Vec3 normDirection = glm::normalize(inRay.direction());

  const double cosTheta = std::min(glm::dot(-normDirection, hit.normal), 1.0);
  const double sinTheta = std::sqrt(1.0 - cosTheta * cosTheta);
  const bool cantRefract = refractionRatio * sinTheta > 1.0;

  Vec3 direction;
  if (cantRefract || reflectance(cosTheta, refractionRatio) > Util::randomDouble()) {
    direction = reflect(normDirection, hit.normal);
  } else {
    direction = glm::refract(normDirection, hit.normal, refractionRatio);
  }

  return Scatter{Ray(hit.point, direction), attenuation};
}
