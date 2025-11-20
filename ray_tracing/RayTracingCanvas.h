#pragma once

#include <cmath>
#include <tuple>
#include <limits>
#include <vector>

#include "../common/Mat.h"
#include "../common/Sphere.h"
#include "../common/CanvasBase.h"
#include "Light.h"

class RayTracingCanvas final : public CanvasBase
{
    static constexpr float viewport_size = 1.0;
    static constexpr float projection_plane_z = 1.0;

public:
    RayTracingCanvas(const char *window_title, const size_t width, const size_t height, unsigned int max_ray_recursion)
        : CanvasBase(window_title, width, height),
          _camera_position({0, 0, 0}),
          _camera_orientation(Mat::get_identity_matrix()),
          _max_ray_recursion(max_ray_recursion) {}

    void set_camera_position(const Vec3f &position)
    {
        _camera_position = position;
    }

    void set_camera_orientation(const Mat &orientation)
    {
        _camera_orientation = orientation;
    }

    void add_sphere(Sphere &sphere, const Color &color, float specular, float reflectivity)
    {
        _spheres.push_back(&sphere);
        _sphere_colors.push_back(color);
        _speculars.push_back(specular);
        _reflectivities.push_back(reflectivity);
    }

    void add_light(Light *light)
    {
        _lights.push_back(light);
    }

    void draw() const
    {
        constexpr auto min_t{projection_plane_z};

        const auto half_width = sci(_width / 2);
        const auto half_height = sci(_height / 2);

        for (auto x = -half_width; x < half_width; x++)
        {
            for (auto y = -half_height; y < half_height; y++)
            {
                Vec2i ray_canvas_pos{x, y};
                const auto ray_dir_v4 = _camera_orientation * canvas_to_viewport(ray_canvas_pos);
                const auto ray_dir_v3 = Vec3f{ray_dir_v4.x, ray_dir_v4.y, ray_dir_v4.z};

                const auto c = trace_ray(_camera_position, ray_dir_v3, min_t, _max_ray_recursion);
                put_pixel(ray_canvas_pos, c);
            }
        }
    }

private:
    Vec3f _camera_position;
    Mat _camera_orientation;
    std::vector<Sphere *> _spheres;
    std::vector<Color> _sphere_colors;
    std::vector<Light *> _lights;
    std::vector<float> _speculars;
    std::vector<float> _reflectivities;
    unsigned int _max_ray_recursion;

    Vec3f canvas_to_viewport(const Vec2i &pt) const
    {
        return {scf(pt.x) * viewport_size / scf(_width),
                scf(pt.y) * viewport_size / scf(_height),
                projection_plane_z};
    }

    float compute_lighting(const Vec3f &point, const Vec3f &normal, const Vec3f &ray_dir, float specular) const
    {
        float intensity = 0.0f;
        const auto ray_dir_length = compute_vector_length(ray_dir);

        for (auto &light : _lights)
        {
            if (light->light_type == Light::LightType::Ambient)
            {
                intensity += light->intensity;
            }
            else
            {
                // Vector Length
                Vec3f vec_l = light->position;
                auto max_t = std::numeric_limits<float>::max();
                if (light->light_type == Light::LightType::Point)
                {
                    vec_l = vec_l - point;
                    max_t = 1;
                }

                auto intersection = find_closest_sphere_intersection(point, vec_l, 0.01f, max_t);

                if (std::get<0>(intersection) >= 0)
                {
                    continue;
                }

                // Diffuse lighting
                const auto n_dot_l = compute_dot_product(normal, vec_l);
                if (n_dot_l > 0)
                {
                    // vec_l will be 1 if directional light since no point
                    intensity += light->intensity * n_dot_l / compute_vector_length(vec_l);
                }

                // Specular lighting
                const auto vec_r = ((2.0f * compute_dot_product(normal, vec_l)) * normal) - vec_l;
                const auto r_dot_v = compute_dot_product(vec_r, -1 * ray_dir);
                if (r_dot_v > 0)
                {
                    const auto a = compute_vector_length(vec_r);
                    const auto b = r_dot_v / (a * ray_dir_length);
                    const auto s = std::pow(b, specular);
                    intensity += light->intensity * s;
                }
            }
        }

        return intensity;
    }

    static Vec3f reflect_ray(const Vec3f &v1, const Vec3f &v2)
    {
        return ((2.0f * compute_dot_product(v1, v2)) * v2) - v1;
    }

    Color trace_ray(const Vec3f &camera_pos, const Vec3f &ray_dir, float min_t, unsigned int recursion_depth) const
    {
        const auto intersection = find_closest_sphere_intersection(camera_pos, ray_dir, min_t, std::numeric_limits<float>::max());
        const auto closest_sphere_idx = std::get<0>(intersection);
        const auto closest_t = std::get<1>(intersection);

        if (closest_sphere_idx < 0)
        {
            return Color::black;
        }

        const auto sphere = _spheres[closest_sphere_idx];
        const auto specular = _speculars[closest_sphere_idx];
        const auto color = _sphere_colors[closest_sphere_idx];
        const auto reflectivity = _reflectivities[closest_sphere_idx];

        const auto point = camera_pos + (closest_t * ray_dir);
        auto normal = point - sphere->center;

        // Make normal a unit vector
        normal = normal / compute_vector_length(normal);

        const auto intensity = compute_lighting(point, normal, ray_dir, specular);

        const auto local_color = color * intensity;

        if (reflectivity <= 0.0f || recursion_depth <= 0)
        {
            return local_color;
        }

        const auto reflected_ray = reflect_ray(-ray_dir, normal);
        const auto reflected_color = trace_ray(point, reflected_ray, 0.01f, recursion_depth - 1);

        const auto c1 = local_color * (1.0f - reflectivity);
        const auto c2 = reflected_color * reflectivity;

        return c1 + c2;
    }

    std::tuple<int, float> find_closest_sphere_intersection(const Vec3f &camera_pos, const Vec3f &ray_dir, float min_t, float max_t) const
    {
        int sphere_idx = -1;
        float intersection = max_t;
        for (size_t i = 0; i < _spheres.size(); i++)
        {
            Vec2f intersections;
            const auto intersects = intersect_ray_sphere(camera_pos, ray_dir, *_spheres[i], intersections);

            if (!intersects)
            {
                continue;
            }

            if (intersections.x < intersection && intersections.x > min_t)
            {
                intersection = intersections.x;
                sphere_idx = i;
            }

            if (intersections.y < intersection && intersections.y > min_t)
            {
                intersection = intersections.y;
                sphere_idx = i;
            }
        }

        return {sphere_idx, intersection};
    }

    static bool intersect_ray_sphere(const Vec3f &camera_pos, const Vec3f &ray_dir, const Sphere &sphere, Vec2f &intersections)
    {
        const auto camera_to_sphere_center = camera_pos - sphere.center;

        const auto a = compute_dot_product(ray_dir, ray_dir);
        const auto b = 2 * compute_dot_product(camera_to_sphere_center, ray_dir);
        const auto c = compute_dot_product(camera_to_sphere_center, camera_to_sphere_center) - sphere.radius * sphere.radius;

        const auto discriminant = b * b - 4 * a * c;
        if (discriminant < 0)
        {
            return false;
        }

        const auto srd = std::sqrt(discriminant);
        const auto t1 = (-b + srd) / (2 * a);
        const auto t2 = (-b - srd) / (2 * a);

        intersections = {t1, t2};

        return true;
    }
};