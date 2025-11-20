#include <iostream>

#include "../common/misc.h"
#include "../common/Mat.h"
#include "Canvas.h"
#include "A3DBModel.h"
#include "STLModel.h"
#include "ModelInstance.h"

int main(int argc, char *argv[])
{
    // Create a canvas
    Canvas c("Zack Dupree - My Canvas", 600, 600);

    auto cube = A3DBModel::load("./cube.a3db");
    if (cube == nullptr)
    {
        std::cout << "Failed to load a3db!" << std::endl;
        return -1;
    }

    ModelInstance cube_instance1{*cube, {-1.5, 0, 7}, 0.75};
    ModelInstance cube_instance4{*cube, {-1.5, 0, 3}, 0.75};
    ModelInstance cube_instance2{*cube, {1.25, 2.5, 7.5}, 1.0, 195.0f, {0.0f, 1.0f, 0.0f}};
    ModelInstance cube_instance3{*cube, {-1.5, 1, 0}};

    c.set_camera_position({-3, 1, 2});
    c.set_camera_orientation(Mat::get_rotation_matrix(30, {0, 1, 0}));

    while (should_keep_rendering())
    {
        c.clear();

        c.draw_simple_model(cube_instance1);
        c.draw_simple_model(cube_instance2);

        c.present();
    }
    return 0;
}
