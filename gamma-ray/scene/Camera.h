#pragma once

#include <ray/Ray.h>
#include <Vec.h>

namespace gamma {
class Camera {
 public:
  Camera();

  [[nodiscard]] Ray getRay(double u, double v) const;

 private:
  Point3 m_origin;
  Point3 m_bottomLeftCorner;
  Vec3 m_horizontal;
  Vec3 m_vertical;
};

}  // namespace gamma
