#pragma once

#include <ray/Ray.h>
#include <Vec.h>

namespace gamma {
class Camera {
 public:
  Camera(
      const Point3& lookFrom,
      const Point3& lookTo,
      const Vec3& up,
      double vFoV,
      double aspectRatio,
      double aperture,
      double focusDistance);

  [[nodiscard]] Ray getRay(double s, double t) const;

 private:
  Point3 m_origin;
  Point3 m_bottomLeftCorner;
  Vec3 m_horizontal;
  Vec3 m_vertical;

  Vec3 m_u;
  Vec3 m_v;
  Vec3 m_w;

  double m_lensRadius;
};

}  // namespace gamma
