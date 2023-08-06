#include <entity/EntityCollection.h>
#include <entity/Sphere.h>
#include <ray/Ray.h>
#include <scene/Camera.h>
#include <Util.h>

#include <glm/gtx/norm.hpp>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#include <iostream>
#include <string>
#include <vector>

#include "material/DielectricMaterial.h"
#include "material/DiffuseMaterial.h"
#include "material/Material.h"
#include "material/MetalMaterial.h"

using namespace gamma;

void writeImage(
    const std::string& fileName,
    size_t image_width,
    size_t image_height,
    size_t samplesPerPixel,
    const std::vector<Colour>& image) {
  std::vector<uint8_t> imageData(image_height * image_width * 3);

  for (size_t i = 0; i < image.size(); i++) {
    Colour pixelColour = image[i];
    pixelColour /= samplesPerPixel;
    pixelColour = glm::sqrt(pixelColour);

    imageData[3 * i] = static_cast<uint8_t>(255 * pixelColour.r);
    imageData[3 * i + 1] = static_cast<uint8_t>(255 * pixelColour.g);
    imageData[3 * i + 2] = static_cast<uint8_t>(255 * pixelColour.b);
  }

  stbi_write_png(fileName.c_str(), image_width, image_height, 3, imageData.data(), image_width * 3);
}

Colour rayColour(const Ray& ray, const EntityCollection& world, int depth) {
  if (depth == 0) {
    return Colour(0);
  }

  if (const auto hitResult = world.hit(ray, 0.001, std::numeric_limits<double>::infinity())) {
    if (const auto scatter = hitResult->material->scatter(ray, *hitResult)) {
      return scatter->attenuation * rayColour(scatter->ray, world, depth - 1);
    }
    return {0, 0, 0};
  }
  const Colour dir = ray.direction();
  const auto t = 0.5 * (dir.y + 1.0);
  return (1.0 - t) * Colour(1.0, 1.0, 1.0) + t * Colour(0.5, 0.7, 1.0);
}

int main(int argc, char* argv[]) {
  constexpr double aspectRatio = 16.0 / 9.0;
  constexpr size_t image_width = 400;
  constexpr auto image_height = static_cast<size_t>(image_width / aspectRatio);

  constexpr size_t samplesPerPixel = 100;
  constexpr int sampleDepth = 50;

  constexpr double viewportHeight = 2.0;
  constexpr double viewportWidth = viewportHeight * aspectRatio;
  constexpr double focalLength = 1.0;

  constexpr Point3 origin(0.0);
  constexpr Vec3 horizontal(viewportWidth, 0, 0);
  constexpr Vec3 vertical(0, viewportHeight, 0);
  constexpr Vec3 topLeftCorner = origin - horizontal / 2. + vertical / 2. - Vec3(0, 0, focalLength);

  auto ground = std::make_shared<DiffuseMaterial>(Colour(0.8, 0.8, 0.0));
  auto center = std::make_shared<DiffuseMaterial>(Colour(0.7, 0.3, 0.3));
  auto left = std::make_shared<DielectricMaterial>(1.5);
  auto right = std::make_shared<MetalMaterial>(Colour(0.8, 0.6, 0.2), 0.0);

  EntityCollection world{
      std::make_shared<Sphere>(Point3(0, -100.5, -1), 100, ground),
      std::make_shared<Sphere>(Point3(0, 0, -1), 0.5, center),
      std::make_shared<Sphere>(Point3(-1.0, 0, -1), 0.5, left),
      std::make_shared<Sphere>(Point3(1.0, 0, -1), 0.5, right)};

  constexpr Point3 lookFrom{3, 3, 2};
  constexpr Point3 lookAt{0, 0, -1};
  constexpr Vec3 vUp{0, 1, 0};
  constexpr double aperture = 2.0;
  const double focusDistance = glm::distance(lookFrom, lookAt);

  Camera camera(lookFrom, lookAt, vUp, 20, aspectRatio, aperture, focusDistance);

  if (argc < 2) {
    return -1;
  }

  const std::string filename = argv[1];

  std::vector<Colour> image(image_width * image_height);
  for (size_t j = 0; j < image_height; ++j) {
    std::cout << "\rScanlines remaining: " << image_height - j << "     " << std::flush;
    for (size_t i = 0; i < image_width; ++i) {
      for (int s = 0; s < samplesPerPixel; ++s) {
        const auto u = (static_cast<double>(i) + Util::randomDouble()) / (image_width - 1);
        const auto v =
            (static_cast<double>(image_height - j - 1) + Util::randomDouble()) / (image_height - 1);
        Ray ray = camera.getRay(u, v);

        const size_t index = (i + j * image_width);
        image[index] += rayColour(ray, world, sampleDepth);
      }
    }
  }

  writeImage(filename, image_width, image_height, samplesPerPixel, image);

  std::cout << "\nDone!\n";

  return 0;
}
