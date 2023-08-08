#include "Sphere.h"

#include <ray/Ray.h>

using namespace gamma;

Sphere::Sphere(const Point3& centre, double radius, const std::shared_ptr<Material>& material)
    : m_centre(centre),
      m_radius(radius),
      m_material(material),
      m_boundingBox(centre - Vec3(radius), centre + Vec3(radius)) {
}

std::optional<Hit> Sphere::hit(const Ray& ray, const Interval& tInterval) const {
  const Vec3 oc = ray.origin() - m_centre;
  const double a = glm::dot(ray.direction(), ray.direction());
  const double half_b = glm::dot(oc, ray.direction());
  const double c = glm::dot(oc, oc) - m_radius * m_radius;
  const double discriminant = half_b * half_b - a * c;

  if (discriminant < 0) {
    return std::nullopt;
  }

  const double sqrtDisc = std::sqrt(discriminant);
  double root = (-half_b - sqrtDisc) / a;
  if (root < tInterval.min || root > tInterval.max) {
    root = (-half_b + sqrtDisc) / a;
    if (root < tInterval.min || root > tInterval.max) {
      return std::nullopt;
    }
  }

  const Point3 hitPoint = ray.at(root);
  const Vec3 outwardNormal = (hitPoint - m_centre) / m_radius;
  return Hit{ray, root, outwardNormal, m_material};
}

AABB Sphere::boundingBox() const {
  return m_boundingBox;
}
