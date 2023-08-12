
set(gamma-ray_sources
  gamma-ray.cpp
  entity/Entity.cpp
  entity/Entity.h
  entity/EntityCollection.cpp
  entity/EntityCollection.h
  entity/BVHEntityCollection.cpp
  entity/BVHEntityCollection.h
  entity/Sphere.cpp
  entity/Sphere.h
  material/DielectricMaterial.cpp
  material/DielectricMaterial.h
  material/DiffuseMaterial.cpp
  material/DiffuseMaterial.h
  material/Material.cpp
  material/Material.h
  material/MetalMaterial.cpp
  material/MetalMaterial.h
  ray/AABB.cpp
  ray/AABB.h
  ray/Hit.cpp
  ray/Hit.h
  ray/Interval.cpp
  ray/Interval.h
  ray/Ray.cpp
  ray/Ray.h
  scene/Camera.cpp
  scene/Camera.h
  ThreadPool.cpp
  ThreadPool.h
  Util.cpp
  Util.h
  Vec.h
)

# Add source to this project's executable.
add_executable (gamma-ray ${gamma-ray_sources})
target_include_directories(gamma-ray PUBLIC "${CMAKE_SOURCE_DIR}/gamma-ray")

target_link_libraries(gamma-ray glm)

target_include_directories(gamma-ray PRIVATE
${STB_PATH}
)

# TODO: Add tests and install targets if needed.
