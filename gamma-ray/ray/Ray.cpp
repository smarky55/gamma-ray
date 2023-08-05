#include "Ray.h"

using namespace gamma;

Ray::Ray(const Point3& origin, const Vec3& direction): m_origin(origin), m_direction(direction) {
}

Point3 Ray::origin() const {
  return m_origin;
}

Vec3 Ray::direction() const {
  return m_direction;
}

Point3 Ray::at(double t) const {
  return m_origin + m_direction * t;
}
