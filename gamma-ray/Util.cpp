#include "Util.h"

#include <random>
#include <glm/gtx/norm.inl>

using namespace gamma;

double Util::randomDouble(double min, double max) {
  static std::uniform_real_distribution distribution(min, max);
  static std::mt19937 generator;
  return distribution(generator);
}

int Util::randomInt(int min, int max) {
  return static_cast<int>(randomDouble(min, max + 0.99999));
}

Vec3 Util::randomVec3(double min, double max) {
  return {randomDouble(min, max), randomDouble(min, max), randomDouble(min, max)};
}

Vec3 Util::randomInUnitSphere() {
  while (true) {
    const Vec3 p = randomVec3(-1, 1);
    if (length2(p) < 1) {
      return p;
    }
  }
}

Vec3 Util::randomInUnitDisk() {
  while (true) {
    const Vec3 p(randomDouble(-1, 1), randomDouble(-1, 1), 0);
    if (length2(p) < 1) {
      return p;
    }
  }
}

Vec3 Util::randomUnitVector() {
  return glm::normalize(randomInUnitSphere());
}
