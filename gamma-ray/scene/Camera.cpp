#include "Camera.h"

#include <Vec.h>

#include <numbers>

using namespace gamma;

Camera::Camera(Point3 lookFrom, Point3 lookTo, Vec3 up, double vFoV, double aspectRatio) {
  const double theta = (std::numbers::pi * vFoV) / 180;
  const double h = std::tan(theta / 2);
  const double viewportHeight = 2.0 * h;
  const double viewportWidth = viewportHeight * aspectRatio;

  Vec3 w = glm::normalize(lookFrom - lookTo);
  Vec3 u = glm::normalize(glm::cross(up, w));
  Vec3 v = glm::cross(w, u);

  m_origin = lookFrom;
  m_horizontal = viewportWidth * u;
  m_vertical = viewportHeight * v;
  m_bottomLeftCorner = m_origin - m_horizontal / 2. - m_vertical / 2. - w;
}

Ray Camera::getRay(double s, double t) const {
  return {m_origin, m_bottomLeftCorner + s * m_horizontal + t * m_vertical - m_origin};
}
