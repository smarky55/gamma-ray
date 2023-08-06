#include "Camera.h"

#include <Util.h>
#include <Vec.h>

#include <numbers>

using namespace gamma;

Camera::Camera(
    const Point3& lookFrom,
    const Point3& lookTo,
    const Vec3& up,
    double vFoV,
    double aspectRatio,
    double aperture,
    double focusDistance) {
  const double theta = (std::numbers::pi * vFoV) / 180;
  const double h = std::tan(theta / 2);
  const double viewportHeight = 2.0 * h;
  const double viewportWidth = viewportHeight * aspectRatio;

  m_w = glm::normalize(lookFrom - lookTo);
  m_u = glm::normalize(glm::cross(up, m_w));
  m_v = glm::cross(m_w, m_u);

  m_origin = lookFrom;
  m_horizontal = focusDistance * viewportWidth * m_u;
  m_vertical = focusDistance * viewportHeight * m_v;
  m_bottomLeftCorner = m_origin - m_horizontal / 2. - m_vertical / 2. - focusDistance * m_w;

  m_lensRadius = aperture / 2;
}

Ray Camera::getRay(double s, double t) const {
  const Vec3 rd = m_lensRadius * Util::randomInUnitDisk();
  const Vec3 offset = m_u * rd.x + m_v * rd.y;

  return {
      m_origin + offset,
      m_bottomLeftCorner + s * m_horizontal + t * m_vertical - (m_origin + offset)};
}
