#include <iostream>

#include "../common/misc.h"
#include "../common/Mat.h"
#include "Canvas.h"
#include "A3DBModel.h"
#include "ModelInstance.h"

int main( int argc, char* argv [] )
{
    // Create a canvas
    Canvas c("Zack Dupree - My Canvas", 600, 600);

    const Vec3f cube_ftl = {-2, 0.5, 5};
    const Vec3f cube_ftr = {-1, 0.5, 5};
    const Vec3f cube_btl = {-2, 0.5, 6};
    const Vec3f cube_btr = {-1, 0.5, 6};
    const Vec3f cube_fbl = {-2, -0.5, 5};
    const Vec3f cube_fbr = {-1, -0.5, 5};
    const Vec3f cube_bbl = {-2, -0.5, 6};
    const Vec3f cube_bbr = {-1, -0.5, 6};

    // while we are still running
    while( should_keep_rendering() )
    {
        c.clear();


        //c.draw_line_2d_b({-200, -100}, {240, 120}, Color::crimson);

        c.draw_line_3d(cube_ftl, cube_ftr, Color::blue);
        c.draw_line_3d(cube_ftl, cube_fbl, Color::blue);
        c.draw_line_3d(cube_ftl, cube_btl, Color::blue);
        c.draw_line_3d(cube_bbl, cube_btl, Color::blue);
        c.draw_line_3d(cube_bbl, cube_fbl, Color::blue);
        c.draw_line_3d(cube_bbl, cube_bbr, Color::blue);
        c.draw_line_3d(cube_fbr, cube_ftr, Color::blue);
        c.draw_line_3d(cube_fbr, cube_bbr, Color::blue);
        c.draw_line_3d(cube_fbr, cube_fbl, Color::blue);
        c.draw_line_3d(cube_btr, cube_ftr, Color::blue);
        c.draw_line_3d(cube_btr, cube_btl, Color::blue);
        c.draw_line_3d(cube_btr, cube_bbr, Color::blue);

        c.present();
    }
    return 0 ;
}
