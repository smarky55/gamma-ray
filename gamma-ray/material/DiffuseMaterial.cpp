#include "DiffuseMaterial.h"

#include <Util.h>
#include <ray/Hit.h>

#include <glm/ext.hpp>

using namespace gamma;

DiffuseMaterial::DiffuseMaterial(const Colour& albedo) : m_albedo(albedo) {
}

std::optional<Scatter> DiffuseMaterial::scatter(const Ray& inRay, const Hit& hit) const {
  Vec3 scatterDir = hit.normal + Util::randomUnitVector();

  if (glm::all(glm::epsilonEqual(scatterDir, Vec3(0), 1e-8))) {
    scatterDir = hit.normal;
  }

  return Scatter{Ray(hit.point, scatterDir), m_albedo};
}
