#pragma once

#include <cmath>
#include <memory>
#include <vector>

#include "../common/Mat.h"
#include "../common/Plane.h"
#include "../common/CanvasBase.h"
#include "ModelInstance.h"

class Canvas final : public CanvasBase
{
    struct CorrespondingCoordinateLists
    {
        std::vector<float> left{};
        std::vector<float> right{};
    };

    static constexpr float viewport_size = 1.0f;
    static constexpr float projection_plane_z = 1.0f;
    static const Plane clipping_planes[5];

public:
    Canvas(const char *window_title, size_t width, size_t height)
        : CanvasBase(window_title, width, height),
          _camera_position({0.0, 0.0, 0.0}),
          _camera_orientation(Mat::get_identity_matrix()),
          _camera_transform(Mat::get_identity_matrix())
    {
        _depth_buffer = std::vector<float>(_width * _height, 0.0);
    }

    void clear() override
    {
        CanvasBase::clear();
        _depth_buffer = std::vector<float>(_width * _height, 0.0);
    }

    void set_camera_position(const Vec3f &position)
    {
        _camera_position = position;
        compose_camera_transform();
    }

    void set_camera_orientation(const Mat &orientation)
    {
        _camera_orientation = orientation;
        compose_camera_transform();
    }

    void draw_line_3d(const Vec3f &v1, const Vec3f &v2, const Color &color) const
    {
        draw_line_2d(project_vertex(v1), project_vertex(v2), color);
    }

    void draw_simple_model(const ModelInstance &instance)
    {
        const auto overall_transform = _camera_transform * instance.get_transformation();

        const auto clipped_model = clip_model(instance, overall_transform);

        if (clipped_model == nullptr)
        {
            return;
        }

        std::vector<Vec2i> projected_vertices(clipped_model->vertices.size());
        for (size_t i = 0; i < clipped_model->vertices.size(); i++)
        {
            projected_vertices[i] = project_vertex(clipped_model->vertices[i]);
        }

        for (auto &triangle : clipped_model->triangles)
        {
            // Back-face culling
            const auto normal = compute_triangle_normal(
                clipped_model->vertices[triangle.vertex_indices.x],
                clipped_model->vertices[triangle.vertex_indices.y],
                clipped_model->vertices[triangle.vertex_indices.z]);

            const auto vertex = clipped_model->vertices[triangle.vertex_indices.x];

            if (compute_dot_product(normal, vertex) <= 0)
            {
                continue;
            }

            draw_triangle_2d_filled(
                projected_vertices[triangle.vertex_indices.x],
                projected_vertices[triangle.vertex_indices.y],
                projected_vertices[triangle.vertex_indices.z],
                clipped_model->vertices[triangle.vertex_indices.x].z,
                clipped_model->vertices[triangle.vertex_indices.y].z,
                clipped_model->vertices[triangle.vertex_indices.z].z,
                triangle.color);
        }
    }

    void draw_triangle_2d(Vec2i pt1, Vec2i pt2, Vec2i pt3, const Color &color) const
    {
        draw_line_2d(pt1, pt2, color);
        draw_line_2d(pt2, pt3, color);
        draw_line_2d(pt3, pt1, color);
    }

    void draw_triangle_2d_filled(
        Vec2i pt1,
        Vec2i pt2,
        Vec2i pt3,
        float pt1_z,
        float pt2_z,
        float pt3_z,
        const Color &color)
    {
        if (pt2.y < pt1.y)
        {
            std::swap(pt1, pt2);
            std::swap(pt1_z, pt2_z);
        }
        if (pt3.y < pt1.y)
        {
            std::swap(pt1, pt3);
            std::swap(pt1_z, pt3_z);
        }
        if (pt3.y < pt2.y)
        {
            std::swap(pt2, pt3);
            std::swap(pt2_z, pt3_z);
        }

        const auto x_coords_for_each_y = interpolate_between_triangle_edges(
            pt1.y, scf(pt1.x),
            pt2.y, scf(pt2.x),
            pt3.y, scf(pt3.x));

        const auto _inv_z_coords_for_each_y = interpolate_between_triangle_edges(
            pt1.y, 1.0f / pt1_z,
            pt2.y, 1.0f / pt2_z,
            pt3.y, 1.0f / pt3_z);

        for (auto y = pt1.y; y <= pt3.y; y++)
        {
            const auto x_start = sci(x_coords_for_each_y.left[y - pt1.y]);
            const auto x_stop = sci(x_coords_for_each_y.right[y - pt1.y]);

            const auto zl = _inv_z_coords_for_each_y.left[y - pt1.y];
            const auto zr = _inv_z_coords_for_each_y.right[y - pt1.y];

            const auto zbetween = interpolate(x_start, zl, x_stop, zr);

            for (int x = x_start; x <= x_stop; x++)
            {
                if (check_and_update_depth_buffer(x, y, zbetween[x - x_start]))
                {
                    put_pixel({x, y}, color);
                }
            }
        }
    }

    bool check_and_update_depth_buffer(int x, int y, float inverse_z)
    {
        const auto w = sci(_width);
        const auto h = sci(_height);

        // Convert from center oriented coordinates to top left down
        x = w / 2 + x;
        y = h / 2 - y - 1;
        if (x < 0 || x >= w || y < 0 || y >= h)
        {
            return false;
        }

        const auto offset = w * y + x;
        if (_depth_buffer[offset] < inverse_z)
        {
            _depth_buffer[offset] = inverse_z;
            return true;
        }

        return false;
    }

    void draw_line_2d_d(Vec2i pt1, Vec2i pt2, const Color &color) const
    {
        const auto dx = pt2.x - pt1.x;
        const auto dy = pt2.y - pt1.y;

        if (std::abs(dx) > std::abs(dy))
        {
            // Line is horizontal-ish
            if (dx < 0)
            {
                std::swap(pt1, pt2);
            }

            const auto m = scf(dy) / scf(dx);
            auto y = scf(pt1.y);
            for (int x = pt1.x; x <= pt2.x; x++)
            {
                put_pixel({x, sci(y)}, color);
                y += m;
            }
        }
        else
        {
            if (dy < 0)
            {
                std::swap(pt1, pt2);
            }

            const auto m = scf(dx) / scf(dy);
            auto x = scf(pt1.x);

            for (int y = pt1.y; y <= pt2.y; y++)
            {
                put_pixel({sci(x), y}, color);
                x += m;
            }
        }
    }

    void draw_line_2d(Vec2i pt1, Vec2i pt2, const Color &color) const
    {
        const auto dx = pt2.x - pt1.x;
        const auto dy = pt2.y - pt1.y;

        if (std::abs(dx) > std::abs(dy))
        {
            // Line is horizontal-ish
            if (dx < 0)
            {
                std::swap(pt1, pt2);
            }

            const auto ys = interpolate(pt1.x, scf(pt1.y), pt2.x, scf(pt2.y));

            for (int x = pt1.x; x <= pt2.x; x++)
            {
                put_pixel({x, sci(ys[x - pt1.x])}, color);
            }
        }
        else
        {
            // Line is vertical-ish
            if (dy < 0)
            {
                std::swap(pt1, pt2);
            }

            const auto xs = interpolate(pt1.y, scf(pt1.x), pt2.y, scf(pt2.x));

            for (int y = pt1.y; y <= pt2.y; y++)
            {
                put_pixel({sci(xs[y - pt1.y]), y}, color);
            }
        }
    }

private:
    Vec3f _camera_position;
    Mat _camera_orientation;
    Mat _camera_transform;
    std::vector<float> _depth_buffer;

    void compose_camera_transform()
    {
        _camera_transform = _camera_orientation.transpose() * Mat::get_translation_matrix(-_camera_position);
    }

    std::unique_ptr<Model> clip_model(const ModelInstance &instance, const Mat &transform) const
    {
        const auto transformed_center = transform * instance.model.bounding_sphere.center;
        const auto transformed_radius = instance.model.bounding_sphere.radius * instance.get_scale();

        for (auto &clipping_plane : clipping_planes)
        {
            const auto distance = compute_dot_product(clipping_plane.normal, transformed_center) + clipping_plane.distance;
            if (distance < -transformed_radius)
            {
                return nullptr;
            }
        }

        std::vector<Vec3f> vertices(instance.model.vertices.size());
        for (size_t i = 0; i < instance.model.vertices.size(); i++)
        {
            const auto tv = transform * instance.model.vertices[i];
            vertices[i] = {tv.x, tv.y, tv.z};
        }

        // Clip each triangle (with transformed vertices) against each successive plane

        // Copy model traiangles to vector we will call "unclipped"

        std::vector<Triangle> unclipped_triangles{instance.model.triangles};

        // Go through each of the clipping planes
        for (auto &clipping_plane : clipping_planes)
        {
            // Create empty vector to hold the triangles after they are clipped
            std::vector<Triangle> clipped_triangles;

            // Go through each of the triangles (for the current clipping plane)
            for (auto &unclipped_triangle : unclipped_triangles)
            {
                // Add the clipped triangles to the clipped triangle vector
                clip_triangle(clipping_plane, unclipped_triangle, vertices, clipped_triangles);
            }

            // Vector now has triangles clipped relative to the current clipping plane
            // Copy them to the unclipped vector because they have not yet been clipped
            // relative to the next clipping plane

            unclipped_triangles = std::vector<Triangle>{clipped_triangles};
        }

        // No next clipping plane, so triangles that are in unclipped are actually
        // fully clipped now, so pass back new model made up of the clipped triangles
        return std::make_unique<Model>(Model{vertices, unclipped_triangles});
    }

    void clip_triangle(const Plane &plane, const Triangle &triangle, std::vector<Vec3f> &vertices, std::vector<Triangle> &triangles) const
    {
        const auto dist_from_plane_v1 = compute_dot_product(plane.normal, vertices[triangle.vertex_indices.x]) + plane.distance;
        const auto dist_from_plane_v2 = compute_dot_product(plane.normal, vertices[triangle.vertex_indices.y]) + plane.distance;
        const auto dist_from_plane_v3 = compute_dot_product(plane.normal, vertices[triangle.vertex_indices.z]) + plane.distance;

        const auto count_in_plane = (dist_from_plane_v1 > 0 ? 1 : 0) +
                                    (dist_from_plane_v2 > 0 ? 1 : 0) +
                                    (dist_from_plane_v3 > 0 ? 1 : 0);

        if (count_in_plane >= 3)
        {
            // Triangle is entirely inside plane, add triangle
            triangles.push_back(triangle);
        }
        else if (count_in_plane == 1)
        {
            // Triangle has one vertex in plane, add one clipped triangle
            // Set A to the vertex inside the plane and idx_a to it's index
            // Set B and C to the other two vertices
            auto a = vertices[triangle.vertex_indices.x];
            auto b = vertices[triangle.vertex_indices.y];
            auto c = vertices[triangle.vertex_indices.z];
            auto idx_a = triangle.vertex_indices.x;

            if (dist_from_plane_v2 > 0)
            {
                a = vertices[triangle.vertex_indices.y];
                b = vertices[triangle.vertex_indices.z];
                c = vertices[triangle.vertex_indices.x];

                idx_a = triangle.vertex_indices.y;
            }
            else if (dist_from_plane_v3 > 0)
            {
                a = vertices[triangle.vertex_indices.z];
                b = vertices[triangle.vertex_indices.x];
                c = vertices[triangle.vertex_indices.y];

                idx_a = triangle.vertex_indices.z;
            }

            //???
            const auto new_b = compute_intersection(a, b, plane);
            const auto new_c = compute_intersection(a, c, plane);

            vertices.push_back(new_b);
            vertices.push_back(new_c);
            const auto idx_b = sci(vertices.size()) - 2;
            const auto idx_c = sci(vertices.size()) - 1;

            triangles.push_back({{idx_a, idx_b, idx_c}, triangle.color});
        }
        else if (count_in_plane == 2)
        {
            // Triangle has two vertices in plane, add two clipped triangles
            // Set C to the vertex outside the plane
            // Set A and B to the other two vertices and idx_a and idx_b to their indices
            auto a = vertices[triangle.vertex_indices.x];
            auto b = vertices[triangle.vertex_indices.y];
            auto c = vertices[triangle.vertex_indices.z];
            auto idx_a = triangle.vertex_indices.x;
            auto idx_b = triangle.vertex_indices.y;

            if (dist_from_plane_v1 <= 0)
            {
                a = vertices[triangle.vertex_indices.y];
                b = vertices[triangle.vertex_indices.z];
                c = vertices[triangle.vertex_indices.x];

                idx_a = triangle.vertex_indices.y;
                idx_b = triangle.vertex_indices.z;
            }
            else if (dist_from_plane_v2 <= 0)
            {
                a = vertices[triangle.vertex_indices.z];
                b = vertices[triangle.vertex_indices.x];
                c = vertices[triangle.vertex_indices.y];

                idx_a = triangle.vertex_indices.z;
                idx_b = triangle.vertex_indices.x;
            }

            const auto new_a = compute_intersection(a, c, plane);
            const auto new_b = compute_intersection(b, c, plane);

            vertices.push_back(new_a);
            vertices.push_back(new_b);
            const auto idx_new_a = sci(vertices.size()) - 2;
            const auto idx_new_b = sci(vertices.size()) - 1;

            triangles.push_back({{idx_a, idx_b, idx_new_a}, triangle.color});
            triangles.push_back({{idx_new_a, idx_b, idx_new_b}, triangle.color});
        }
    }

    Vec2i viewport_to_canvas(const Vec2f &pt) const
    {
        return {
            sci(pt.x * scf(_width) / viewport_size),
            sci(pt.y * scf(_height) / viewport_size)};
    }

    void draw_triangle_3d(const Vec3f &v1, const Vec3f &v2, const Vec3f &v3, const Color &color) const
    {
        const auto projected_v1 = project_vertex(v1);
        const auto projected_v2 = project_vertex(v2);
        const auto projected_v3 = project_vertex(v3);
        draw_triangle_2d(projected_v1, projected_v2, projected_v3, color);
    }

    Vec2i project_vertex(const Vec3f &v) const
    {
        return viewport_to_canvas({v.x * projection_plane_z / v.z,
                                   v.y * projection_plane_z / v.z});
    }
    Vec2i project_vertex(const Vec4f &v) const
    {
        return viewport_to_canvas({v.x * projection_plane_z / v.z,
                                   v.y * projection_plane_z / v.z});
    }

    static std::vector<float> interpolate(int i0, float d0, int i1, float d1)
    {
        if (i0 == i1)
        {
            return std::vector<float>{d0}; // NEED BRACKETS NOT ()
        }

        auto values = std::vector<float>();
        const auto a = (d1 - d0) / scf(i1 - i0);
        auto d = d0;
        for (int i = i0; i <= i1; i++)
        {
            values.push_back(d);
            d += a;
        }

        return values;
    }

    // Assumes that y0 < y1 < y2
    static CorrespondingCoordinateLists interpolate_between_triangle_edges(
        int y0, float v0, int y1, float v1, int y2, float v2)
    {
        auto x01 = interpolate(y0, v0, y1, v1);
        auto x12 = interpolate(y1, v1, y2, v2);
        auto x02 = interpolate(y0, v0, y2, v2);

        // Merge the two short sides
        x01.pop_back();
        x01.insert(x01.end(), x12.begin(), x12.end());

        const auto m = x02.size() / 2;
        auto left = x01;
        auto right = x02;
        if (left[m] > right[m])
        {
            std::swap(left, right);
        }

        return {left, right};
    }
};

const Plane Canvas::clipping_planes[] =
    {
        {{0, 0, 1}, 1},                                    // Near clipping plane
        {{square_root_of_two, 0, square_root_of_two}, 0},  // Left clipping plane
        {{-square_root_of_two, 0, square_root_of_two}, 0}, // Right clipping plane
        {{0, -square_root_of_two, square_root_of_two}, 0}, // Top clipping plane
        {{0, square_root_of_two, square_root_of_two}, 0}   // Bottom clipping plane
};