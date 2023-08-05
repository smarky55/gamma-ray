#pragma once

#include <material/Material.h>

namespace gamma {
class MetalMaterial : public Material {
 public:
  explicit MetalMaterial(const Colour& albedo, double roughness);
  [[nodiscard]] std::optional<Scatter> scatter(const Ray& inRay, const Hit& hit) const override;

 private:
  Colour m_albedo;
  double m_roughness;
};

}  // namespace gamma
