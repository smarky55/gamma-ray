#include <Util.h>
#include <entity/BVHEntityCollection.h>
#include <entity/EntityCollection.h>
#include <entity/Sphere.h>
#include <material/DielectricMaterial.h>
#include <material/DiffuseMaterial.h>
#include <material/Material.h>
#include <material/MetalMaterial.h>
#include <ray/Ray.h>
#include <scene/Camera.h>
#include <ThreadPool.h>

#include <glm/gtx/norm.hpp>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#include <chrono>
#include <iostream>
#include <string>
#include <vector>

using namespace gamma;

constexpr int sampleDepth = 50;
std::atomic<int> scanLinesLeft;

struct Image {
  Image(size_t width, size_t height, size_t samples)
      : width(width), height(height), samples(samples), pixels(width * height) {
  }
  size_t width;
  size_t height;
  size_t samples;
  std::vector<Colour> pixels;
};

void writeImage(const std::string& fileName, const Image& image) {
  std::vector<uint8_t> imageData(image.height * image.width * 3);

  for (size_t i = 0; i < image.pixels.size(); i++) {
    Colour pixelColour = image.pixels[i];
    pixelColour /= image.samples;
    pixelColour = glm::sqrt(pixelColour);

    imageData[3 * i] = static_cast<uint8_t>(255 * pixelColour.r);
    imageData[3 * i + 1] = static_cast<uint8_t>(255 * pixelColour.g);
    imageData[3 * i + 2] = static_cast<uint8_t>(255 * pixelColour.b);
  }

  stbi_write_png(fileName.c_str(), image.width, image.height, 3, imageData.data(), image.width * 3);
}

Colour rayColour(const Ray& ray, const Entity& world, int depth) {
  if (depth == 0) {
    return Colour(0);
  }

  if (const auto hitResult =
          world.hit(ray, Interval(0.001, std::numeric_limits<double>::infinity()))) {
    if (const auto scatter = hitResult->material->scatter(ray, *hitResult)) {
      return scatter->attenuation * rayColour(scatter->ray, world, depth - 1);
    }
    return {0, 0, 0};
  }
  const Colour dir = ray.direction();
  const auto t = 0.5 * (dir.y + 1.0);
  return (1.0 - t) * Colour(1.0, 1.0, 1.0) + t * Colour(0.5, 0.7, 1.0);
}

auto randomScene() {
  std::vector<std::shared_ptr<Entity>> world;

  auto ground = std::make_shared<DiffuseMaterial>(Colour(0.5));
  world.push_back(std::make_shared<Sphere>(Point3(0, -1000, 0), 1000, ground));

  for (int a = -11; a < 11; ++a) {
    for (int b = -11; b < 11; ++b) {
      const double chooseMat = Util::randomDouble();
      Point3 centre{a + 0.9 * Util::randomDouble(), 0.2, b + 0.9 * Util::randomDouble()};
      if (glm::distance(centre, Point3(4, 0.2, 0)) > 0.9) {
        std::shared_ptr<Material> material;
        if (chooseMat < 0.8) {
          Colour albedo = Util::randomVec3() * Util::randomVec3();
          material = std::make_shared<DiffuseMaterial>(albedo);
        } else if (chooseMat < 0.95) {
          Colour albedo = Util::randomVec3(0.5, 1);
          double roughness = Util::randomDouble(0, 0.5);
          material = std::make_shared<MetalMaterial>(albedo, roughness);
        } else {
          material = std::make_shared<DielectricMaterial>(1.5);
        }
        world.push_back(std::make_shared<Sphere>(centre, 0.2, material));
      }
    }
  }

  auto material1 = std::make_shared<DielectricMaterial>(1.5);
  world.push_back(std::make_shared<Sphere>(Point3{0, 1, 0}, 1, material1));

  auto material2 = std::make_shared<DiffuseMaterial>(Colour(0.4, 0.2, 0.1));
  world.push_back(std::make_shared<Sphere>(Point3(-4, 1, 0), 1.0, material2));

  auto material3 = std::make_shared<MetalMaterial>(Colour(0.7, 0.6, 0.5), 0.0);
  world.push_back(std::make_shared<Sphere>(Point3(4, 1, 0), 1.0, material3));

  return BVHEntityCollection{world.begin(), world.end()};
}

void renderLine(const Entity& world, const Camera& camera, Image* image, size_t line) {
  for (size_t i = 0; i < image->width; ++i) {
    for (int s = 0; s < image->samples; ++s) {
      const auto u = (static_cast<double>(i) + Util::randomDouble()) / (image->width - 1);
      const auto v = (static_cast<double>(image->height - line - 1) + Util::randomDouble()) /
                     (image->height - 1);
      Ray ray = camera.getRay(u, v);

      const size_t index = (i + line * image->width);
      image->pixels[index] += rayColour(ray, world, sampleDepth);
    }
  }
  --scanLinesLeft;
}

int main(int argc, char* argv[]) {
  constexpr double aspectRatio = 3.0 / 2.0;
  constexpr size_t image_width = 600;
  constexpr auto image_height = static_cast<size_t>(image_width / aspectRatio);

  constexpr size_t samplesPerPixel = 100;

  constexpr Point3 lookFrom{13, 2, 3};
  constexpr Point3 lookAt{0, 0, 0};
  constexpr Vec3 vUp{0, 1, 0};
  constexpr double aperture = 0.1;
  const double focusDistance = 10.0;

  Camera camera(lookFrom, lookAt, vUp, 20, aspectRatio, aperture, focusDistance);

  auto world = randomScene();

  if (argc < 2) {
    return -1;
  }

  const std::string filename = argv[1];

  ThreadPool pool;

  Image image(image_width, image_height, samplesPerPixel);
  scanLinesLeft = image_height;
  for (size_t j = 0; j < image_height; ++j) {
    pool.enqueue(renderLine, world, camera, &image, j);
  }

  std::chrono::time_point start = std::chrono::system_clock::now();
  while (scanLinesLeft > 0) {
    using namespace std::chrono_literals;

    std::this_thread::sleep_for(1000ms);

    std::chrono::time_point now = std::chrono::system_clock::now();
    double progress = 1 - static_cast<double>(scanLinesLeft) / image_height;
    auto duration = now - start;
    auto remaining = (duration / progress) - duration;

    std::cout << "\rProgress: " << progress * 100 << "%"
              << " Duration: " << std::chrono::duration_cast<std::chrono::seconds>(duration)
              << " Remaining: " << std::chrono::duration_cast<std::chrono::seconds>(remaining)
              << "                ";
  }
  std::chrono::time_point end = std::chrono::system_clock::now();

  std::cout << "\nRender time: " << std::chrono::hh_mm_ss(end - start) << std::endl;

  writeImage(filename, image);

  std::cout << "Done!" << std::endl;

  return 0;
}
