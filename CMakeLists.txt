cmake_minimum_required (VERSION 3.13)

set(CMAKE_CXX_STANDARD 20)

project ("gamma-ray")

set(GLM_PATH "C:/Users/smark/source/lib/glm")
add_subdirectory(${GLM_PATH} glm)

set(STB_PATH "C:/Users/smark/source/lib/stb")

# Include sub-projects.
add_subdirectory ("gamma-ray")
