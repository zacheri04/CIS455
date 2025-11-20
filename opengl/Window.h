#pragma once

#include <stdexcept>

#include "../common/misc.h"

class Window final
{
public:
    explicit Window(const char *window_title)
    {
        construct(window_title, true);
    }

    Window(const char *window_title, GLint window_width, GLint window_height)
        : _window_width(window_width), _window_height(window_height)
    {
        construct(window_title, false);
    }

    Window(Window const &) = delete;
    Window &operator=(Window const &) = delete;

    Window(Window const &&) = delete;
    Window &operator=(Window &&) = delete;

    ~Window()
    {
        glfwDestroyWindow(_main_window);
        glfwTerminate();
    }

    GLFWwindow *get_glfw_window() const
    {
        return _main_window;
    }

    GLint get_window_width() const
    {
        return _window_width;
    }

    GLint get_window_height() const
    {
        return _window_height;
    }

    GLfloat get_aspect_ratio() const
    {
        return scglf(_window_width) / scglf(_window_height);
    }

    bool should_close() const
    {
        return _closing || glfwWindowShouldClose(_main_window);
    }

    void swap_buffers() const
    {
        glfwSwapBuffers(_main_window);
    }

    void poll_events() const
    {
        glfwPollEvents();
    }

    void clear() const
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void close()
    {
        _closing = true;
    }

private:
    GLFWwindow *_main_window = nullptr;
    GLint _window_width = 0;
    GLint _window_height = 0;
    GLint _buffer_width = 0;
    GLint _buffer_height = 0;
    bool _closing = false;

    void construct(const char *window_title, bool full_screen)
    {
        // Initialize GLFW
        if (!glfwInit())
        {
            glfwTerminate();
            throw std::runtime_error("GLFW initialization failed");
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

        GLFWmonitor *monitor = nullptr;

        if (full_screen)
        {
            monitor = glfwGetPrimaryMonitor();
            const auto mode = glfwGetVideoMode(monitor);
            _window_width = mode->width;
            _window_height = mode->height;
            glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
        }

        _main_window = glfwCreateWindow(_window_width, _window_height, window_title, monitor, nullptr);

        if (!_main_window)
        {
            glfwTerminate();
            throw std::runtime_error("GLFW window creation failed");
        }

        glfwGetFramebufferSize(_main_window, &_buffer_width, &_buffer_height);

        glfwMakeContextCurrent(_main_window);

        glewExperimental = GL_TRUE;

        if (glewInit() != GLEW_OK)
        {
            glfwDestroyWindow(_main_window);
            glfwTerminate();
            throw std::runtime_error("GLEW initialization failed");
        }

        glEnable(GL_DEPTH_TEST);
        glViewport(0, 0, _buffer_width, _buffer_height);
    }
};