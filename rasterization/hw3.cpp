#include <iostream>

#include "../common/misc.h"
#include "../common/Mat.h"
#include "Canvas.h"
#include "A3DBModel.h"
#include "STLModel.h"
#include "ModelInstance.h"

int main( int argc, char* argv [] )
{
    // Create a canvas
    Canvas c("Zack Dupree - My Canvas", 600, 600);

    auto pyramid = A3DBModel::load("../pyramid.a3db");

    if(pyramid == nullptr)
    {
        std::cout << "Failed to load a3db!" << std::endl;
        return -1;
    }

    while( should_keep_rendering() )
    {
        c.clear();

        c.draw_simple_model(*pyramid, {-1, 0, 6});

        c.present();
    }
    return 0 ;
}
