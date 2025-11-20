#pragma once

#define STB_IMAGE_IMPLEMENTATION
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#define GLM_ENABLE_EXPERIMENTAL

#if defined(_WIN32)
#pragma warning(push)
#pragma warning(disable : 26812)
#pragma warning(disable : 26451 6262)

#pragma warning(pop)

#endif

#include <SDL.h>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/quaternion.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "stb_image.h"

constexpr float pi = 3.14159265f;                 // pi
constexpr float square_root_of_two = 1.41421356f; // sqrt(2)

#include "Vec.h"
#include "Plane.h"

inline bool should_keep_rendering()
{
    SDL_Event event;
    SDL_PollEvent(&event);
    return event.type != SDL_QUIT;
}

#define scf static_cast<float>
#define sci static_cast<int>

#define scglf static_cast<GLfloat>
#define scgli static_cast<GLint>

inline float compute_dot_product(const Vec3f &v1, const Vec3f &v2)
{
    return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);
}

inline float compute_dot_product(const Vec3f &v1, const Vec4f &v2)
{
    return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);
}

inline Vec3f compute_intersection(const Vec3f &v1, const Vec3f &v2, const Plane &p)
{
    auto t_num = -p.distance - compute_dot_product(p.normal, v1);
    auto t_den = compute_dot_product(p.normal, v2 - v1);
    auto t = t_num / t_den;
    return v1 + t * (v2 - v1);
}

inline Vec3f compute_cross_product(const Vec3f &v0, const Vec3f &v1)
{
    return {
        v0.y * v1.z - v0.z * v1.y,
        -(v0.x * v1.z - v0.z * v1.x),
        v0.x * v1.y - v0.y * v1.x};
}

inline Vec3f compute_triangle_normal(const Vec3f &v0, const Vec3f &v1, const Vec3f &v2)
{
    const auto v0_v1 = v1 - v0;
    const auto v0_v2 = v2 - v0;
    return compute_cross_product(v0_v1, v0_v2);
}

inline float compute_vector_length(const Vec3f &v)
{
    return std::sqrt(compute_dot_product(v, v));
}