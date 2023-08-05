#pragma once

#include <material/Material.h>

namespace gamma {
class DielectricMaterial : public Material {
public:
  explicit DielectricMaterial(double refractiveIndex);

  [[nodiscard]] std::optional<Scatter> scatter(const Ray& inRay, const Hit& hit) const override;

private:
  double m_refractiveIndex;
};

}  // namespace gamma
