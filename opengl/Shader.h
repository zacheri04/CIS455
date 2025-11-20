#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include "../common/misc.h"
#include "Light.h"

class Shader final
{
public:
    Shader(const std::string &shader_dir, const std::string &vertex_shader_file, const std::string &fragment_shader_file)
    {
        compile(read_file(shader_dir + vertex_shader_file), read_file(shader_dir + fragment_shader_file));
    }

    Shader(Shader const &) = delete;
    Shader &operator=(Shader const &) = delete;

    Shader(Shader const &&) = delete;
    Shader &operator=(Shader &&) = delete;

    ~Shader()
    {
        if (_shader_id != 0)
        {
            glDeleteProgram(_shader_id);
        }
    }

    GLuint get_shader_id() const
    {
        return _shader_id;
    }

    void use() const
    {
        glUseProgram(_shader_id);
    }

    // ?
    void set_scene_uniforms(const glm::mat4 &projection, const glm::mat4 &view) const
    {
        glUniformMatrix4fv(_uniform_projection, 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(_uniform_view, 1, GL_FALSE, glm::value_ptr(view));
    }

    void set_model_uniform(const glm::mat4 &model) const
    {
        glUniformMatrix4fv(_uniform_model, 1, GL_FALSE, glm::value_ptr(model));
    }

    // ?
    void set_mesh_uniform(bool has_texture) const
    {
        glUniform1i(_uniform_has_texture, has_texture);
    }

private:
    GLuint _shader_id = 0;
    GLint _uniform_projection = 0;
    GLint _uniform_view = 0;
    GLint _uniform_model = 0;
    GLint _uniform_has_texture = 0;

    static std::string read_file(const std::string &file_name)
    {
        std::cout << file_name << std::endl;
        std::string fc;
        std::ifstream fs(file_name, std::ios::in);

        if (!fs.is_open())
        {
            throw std::runtime_error("Failed reading file: " + file_name);
        }

        std::string l;
        while (std::getline(fs, l))
        {
            fc += l + "\n";
        }

        return fc;
    }

    void compile(const std::string &vertex_code, const std::string &fragment_code)
    {
        // Create shader program
        // Add both shaders
        // Link shaders together
        // Validate shader program
        // Set uniform location ids
        _shader_id = glCreateProgram();

        std::cout << "_shader_id after create = " << _shader_id
                  << " | glIsProgram = " << glIsProgram(_shader_id) << std::endl;

        if (!_shader_id)
        {
            throw std::runtime_error("Failed creating shader program");
        }

        add(vertex_code.c_str(), GL_VERTEX_SHADER);
        add(fragment_code.c_str(), GL_FRAGMENT_SHADER);

        GLint result = 0;
        GLchar error_log[1024] = {0};

        glLinkProgram(_shader_id);
        glGetProgramiv(_shader_id, GL_LINK_STATUS, &result);

        if (!result)
        {
            glGetProgramInfoLog(_shader_id, sizeof(error_log), nullptr, error_log);
            std::cout << error_log << std::endl;
            throw std::runtime_error("Error linking shader program: " + std::string(error_log));
        }

        std::cout << "_shader_id = " << _shader_id
                  << " | glIsProgram = " << glIsProgram(_shader_id) << std::endl;

        std::cout << "glGetProgramiv pointer = " << (void *)glGetProgramiv << std::endl;

        GLint linked = 0;
        glGetProgramiv(_shader_id, GL_LINK_STATUS, &linked);
        std::cout << "Linked = " << linked << std::endl;

        glValidateProgram(_shader_id);
        glGetProgramiv(_shader_id, GL_VALIDATE_STATUS, &result);

        if (!result)
        {
            glGetProgramInfoLog(_shader_id, sizeof(error_log), nullptr, error_log);
            std::cout << error_log << std::endl;
            throw std::runtime_error("Error validating shader program: " + std::string(error_log));
        }

        _uniform_projection = glGetUniformLocation(_shader_id, "projection");
        _uniform_view = glGetUniformLocation(_shader_id, "view");
        _uniform_model = glGetUniformLocation(_shader_id, "model");
        _uniform_has_texture = glGetUniformLocation(_shader_id, "has_texture");
    }

    void add(const char *shader_code, const GLenum shader_type) const
    {
        const GLuint the_shader = glCreateShader(shader_type);

        const GLchar *the_code[1];
        the_code[0] = shader_code;

        GLint code_length[1];
        code_length[0] = scgli(std::strlen(shader_code));

        glShaderSource(the_shader, 1, the_code, code_length);
        glCompileShader(the_shader);

        GLint result = 0;
        GLchar error_log[1024] = {0};

        glGetShaderiv(the_shader, GL_COMPILE_STATUS, &result);
        if (!result)
        {
            glGetShaderInfoLog(the_shader, 1024, nullptr, error_log);
            std::stringstream ss;
            ss << "Error compiling shader (shader type" << shader_type << "):" << error_log;
            throw std::runtime_error(ss.str());
        }

        glAttachShader(_shader_id, the_shader);
    }
};