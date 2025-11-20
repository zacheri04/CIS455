#include <chrono>
#include <iostream>

#include "../common/misc.h"
#include "../common/Sphere.h"
#include "RayTracingCanvas.h"

int main(int argc, char *argv[])
{
    RayTracingCanvas c("Zack Dupree", 600, 600, 5);

    Sphere red = {{0.0, -1.0, 3.0}, 1.0};
    Sphere green = {{-2.0, 0.0, 4.0}, 1.0};
    Sphere blue = {{2.0, 0.0, 4.0}, 1.0};
    Sphere yellow = {{0.0, -5001.0, 0.0}, 5000.0};

    Light my_directional_light = {Light::LightType::Directional, 0.6f, {1, 1, 1}};
    Light my_point_light = {Light::LightType::Point, 0.5f, {2, 1, 0}};
    Light my_ambient_light = {Light::LightType::Ambient, 0.1f};

    c.add_light(&my_ambient_light);
    c.add_light(&my_directional_light);
    c.add_light(&my_point_light);
    c.add_sphere(red, Color::red, 500, 0.5f);
    c.add_sphere(green, Color::lime, 10, 0.5f);
    c.add_sphere(blue, Color::blue, 500, 0.5f);
    c.add_sphere(yellow, Color::yellow, 1000, 0.0f);

    int frames = 0;
    auto then = std::chrono::steady_clock::now();

    float directional_light_angle = 0.0f;
    float camera_angle = 0.0f;

    while (should_keep_rendering())
    {
        const auto camera_x = 2.0f * std::sin(camera_angle);
        const auto camera_z = 2.0f * std::cos(camera_angle) - 15.0f;
        // c.set_camera_position({camera_x, 8, camera_z});
        // c.set_camera_orientation(Mat::get_rotation_matrix(35, {1, 0, 0}));
        my_directional_light.position = {std::sin(directional_light_angle) * 4.0f, 4.0f, std::cos(directional_light_angle) * 4.0f};
        c.clear();
        c.draw();
        c.present();

        auto now = std::chrono::steady_clock::now();
        if (now - then >= std::chrono::seconds{1})
        {
            std::cout << frames << " fps\n";
            frames = 0;
            then = now;
        }
        ++frames;

        directional_light_angle += 0.2f;
        if (directional_light_angle > pi * 2)
        {
            directional_light_angle = 0.0f;
        }

        camera_angle -= 0.2f;
        if (camera_angle > pi * 2)
        {
            camera_angle = 0;
        }
    }

    return 0;
}
