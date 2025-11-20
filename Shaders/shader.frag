#version 330

in vec4 o_vertex_color;
in vec2 o_texture_coord;

out vec4 color;

uniform bool has_texture;
uniform sampler2D texture_data;

void main()
{
    if(has_texture)
    {
        color = texture(texture_data, o_texture_coord);
    }
    else
    {
        color = o_vertex_color;
    }
}