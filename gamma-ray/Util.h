#pragma once

#include <Vec.h>

namespace gamma {
class Util {
public:
  static double randomDouble(double min = 0.0, double max = 1.0);

  static int randomInt(int min, int max);

  static Vec3 randomVec3(double min = 0.0, double max = 1.0);

  static Vec3 randomInUnitSphere();

  static Vec3 randomInUnitDisk();

  static Vec3 randomUnitVector();
};
}
