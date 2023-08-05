#pragma once

#include <ray/Ray.h>
#include <Vec.h>

namespace gamma {
class Camera {
 public:
  Camera(Point3 lookFrom, Point3 lookTo, Vec3 up, double vFoV, double aspectRatio);

  [[nodiscard]] Ray getRay(double s, double t) const;

 private:
  Point3 m_origin;
  Point3 m_bottomLeftCorner;
  Vec3 m_horizontal;
  Vec3 m_vertical;
};

}  // namespace gamma
