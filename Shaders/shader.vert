#version 330

layout (location=0) in vec3 vertex_pos;
layout (location=1) in vec3 vertex_normal;
layout (location=2) in vec4 vertex_color;
layout (location=3) in vec2 texture_uv;

out vec4 o_vertex_color;
out vec2 o_texture_coord;
// + the implicit gl_Position output variable

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

void main()
{
    gl_Position = projection * view * model * vec4(vertex_pos, 1.0);
    o_vertex_color = vertex_color;
    o_texture_coord = texture_uv;
}