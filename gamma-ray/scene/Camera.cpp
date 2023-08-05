#include "Camera.h"

#include <Vec.h>

using namespace gamma;

Camera::Camera() {
  constexpr double aspectRatio = 16.0 / 9.0;
  constexpr double viewportHeight = 2.0;
  constexpr double viewportWidth = viewportHeight * aspectRatio;
  constexpr double focalLength = 1.0;

  m_origin = Point3(0);
  m_horizontal = {viewportWidth, 0, 0};
  m_vertical = {0, viewportHeight, 0};
  m_bottomLeftCorner = m_origin - m_horizontal / 2. - m_vertical / 2. - Vec3(0, 0, focalLength);
}

Ray Camera::getRay(double u, double v) const {
  return {m_origin, m_bottomLeftCorner + u * m_horizontal + v * m_vertical - m_origin};
}
