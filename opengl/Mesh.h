#pragma once

#include "../common/misc.h"
#include "Shader.h"

class Mesh final
{
public:
    Mesh(const GLfloat *vertices, const uint32_t *indices, size_t vertex_count, size_t index_count, bool has_texture, GLuint texture_id)
        : _vertex_count(vertex_count), _index_count(index_count), _has_texture(has_texture), _texture_id(texture_id)
    {

        constexpr GLsizei vertex_array_stride = sizeof(GLfloat) * 12;

        const auto index_array_size = static_cast<GLsizeiptr>(sizeof(uint32_t) * _index_count);
        const auto vertex_array_size = static_cast<GLsizeiptr>(sizeof(GLfloat) * _vertex_count);

        const auto first_coord_byte = reinterpret_cast<void *>(0);
        const auto first_normal_byte = reinterpret_cast<void *>(sizeof(GLfloat) * 3);
        const auto first_color_byte = reinterpret_cast<void *>(sizeof(GLfloat) * 6);
        const auto first_uv_byte = reinterpret_cast<void *>(sizeof(GLfloat) * 10);

        glGenVertexArrays(1, &_vao);
        glBindVertexArray(_vao);

        glGenBuffers(1, &_ibo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_array_size, indices, GL_STATIC_DRAW);

        glGenBuffers(1, &_vbo);
        glBindBuffer(GL_ARRAY_BUFFER, _vbo);
        glBufferData(GL_ARRAY_BUFFER, vertex_array_size, vertices, GL_STATIC_DRAW);

        // Explanation of paramters to glVertexAttribPointer(...);
        // Param 1: Vertex attribute index
        // Param 2: Number of components in this attribute
        // Param 3: Data type of the individual elements in the array
        // Param 4: GL_TRUE to normalize the array, GL_FALSE not to
        // Param 5: # of components per vertex
        // Param 6: First byte in the array for attributes of this type

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, vertex_array_stride, first_coord_byte);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, vertex_array_stride, first_normal_byte);
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, vertex_array_stride, first_color_byte);
        glEnableVertexAttribArray(2);

        glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, vertex_array_stride, first_uv_byte);
        glEnableVertexAttribArray(3);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }

    Mesh(Mesh const &) = delete;
    Mesh &operator=(Mesh const &) = delete;

    Mesh(Mesh const &&) = delete;
    Mesh &operator=(Mesh &&) = delete;

    ~Mesh()
    {
        if (_ibo != 0)
        {
            glDeleteBuffers(1, &_ibo);
        }

        if (_vbo != 0)
        {
            glDeleteBuffers(1, &_vbo);
        }

        if (_vao != 0)
        {
            glDeleteVertexArrays(1, &_vao);
        }
    }

    void render(const Shader &shader) const
    {
        if (_has_texture)
        {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, _texture_id);
        }

        glBindVertexArray(_vao);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ibo);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(_index_count), GL_UNSIGNED_INT, nullptr);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }

    bool get_has_texture() const
    {
        return _has_texture;
    }

private:
    GLuint _vao = 0;
    GLuint _ibo = 0;
    GLuint _vbo = 0;
    size_t _vertex_count;
    size_t _index_count;
    bool _has_texture;
    GLuint _texture_id;
};