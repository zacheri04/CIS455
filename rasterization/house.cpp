#include <iostream>

#include "../common/misc.h"
#include "../common/Mat.h"
#include "Canvas.h"
#include "A3DBModel.h"
#include "ModelInstance.h"

void draw_square_filled(const Vec2i &pt1, const Vec2i &pt2, const Color &color, Canvas &c)
{
    // Define the four corners of the square
    const Vec2i p2 = {pt2.x, pt1.y};
    const Vec2i p4 = {pt1.x, pt2.y};

    // Draw two filled triangles to cover the square
    c.draw_triangle_2d_filled(pt1, p2, pt2, color);
    c.draw_triangle_2d_filled(pt1, pt2, p4, color);
}

int main(int argc, char *argv[])
{
    // Create a canvas
    Canvas c("Zack Dupree - HWK2", 600, 600);

    // while we are still running
    while (should_keep_rendering())
    {
        c.clear();

        // Walls
        draw_square_filled({-200, -200}, {200, 100}, Color::blue_violet, c);

        // Door
        draw_square_filled({-30, -200}, {30, -100}, Color::chartreuse, c);

        // Windows
        draw_square_filled({-150, -75}, {-100, -25}, Color::cyan, c);
        draw_square_filled({150, -75}, {100, -25}, Color::light_gray, c);

        // Roof
        c.draw_triangle_2d_filled({-250, 100}, {250, 100}, {0, 200}, Color::coral);

        c.present();
    }
    return 0;
}
