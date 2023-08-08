#include "AABB.h"

#include "Ray.h"

using namespace gamma;

AABB::AABB(const Interval& ix, const Interval& iy, const Interval& iz) : m_intervals({ix, iy, iz}) {
}

AABB::AABB(const Point3& a, const Point3& b) {
  m_intervals = {
      Interval{std::min(a.x, b.x), std::max(a.x, b.x)},
      Interval{std::min(a.y, b.y), std::max(a.y, b.y)},
      Interval{std::min(a.z, b.z), std::max(a.z, b.z)}};
}

AABB::AABB(const AABB& boxA, const AABB& boxB)
    : m_intervals(
          {Interval(boxA.x(), boxB.x()),
           Interval(boxA.y(), boxB.y()),
           Interval(boxA.z(), boxB.z())}) {
}

bool AABB::hit(const Ray& ray, Interval ray_t) const {
  for (int axis = 0; axis < 3; ++axis) {
    const double invD = 1 / ray.direction()[axis];
    const double origin = ray.origin()[axis];

    double t0 = (m_intervals[axis].min - origin) * invD;
    double t1 = (m_intervals[axis].max - origin) * invD;

    if (invD < 0) {
      using namespace std;
      swap(t0, t1);
    }

    if (t0 > ray_t.min) ray_t.min = t0;
    if (t1 < ray_t.max) ray_t.max = t1;

    if (ray_t.max <= ray_t.min) {
      return false;
    }
  }
  return true;
}

Interval AABB::x() const {
  return m_intervals[0];
}

Interval AABB::y() const {
  return m_intervals[1];
}

Interval AABB::z() const {
  return m_intervals[2];
}
