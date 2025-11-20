#include <iostream>

#include "../common/misc.h"
#include "enable_good_gpus.h"
#include "Light.h"
#include "Model.h"
#include "Shader.h"
#include "Viewer.h"
#include "Window.h"

int main(int argc, char *argv[])
{
    Window main_window("Zachary Dupree", 1280, 1024);

    std::cout << "GL version!!!!: " << glGetString(GL_VERSION) << std::endl;

    Model m1("/Users/zack/Developer/CIS455_FA25/CIS455v2/models/", "cube.obj");
    Shader s1("/Users/zack/Developer/CIS455_FA25/CIS455v2/Shaders/", "shader.vert", "shader.frag");

    auto projection = glm::perspective(glm::radians(45.0f),
                                       main_window.get_aspect_ratio(),
                                       1.0f,
                                       100.0f);

    auto view = glm::lookAt(glm::vec3{0.0f, 3.0f, 10.0f}, {0.0f, 3.0f, 0.0f}, {0.0f, 1.0f, 0.0f});

    while (!main_window.should_close())
    {
        main_window.poll_events();
        main_window.clear();

        s1.set_scene_uniforms(projection, view);
        m1.render(s1);
        // Do our drawing stuff

        main_window.swap_buffers();
    }

    return 0;
}
