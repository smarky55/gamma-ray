#pragma once

#include <material/Material.h>

namespace gamma {
class DiffuseMaterial : public Material {
public:
  explicit DiffuseMaterial(const Colour& albedo);

  [[nodiscard]] std::optional<Scatter> scatter(const Ray& inRay, const Hit& hit) const override;

private:
 Colour m_albedo;
};

}  // namespace gamma
