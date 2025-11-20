#pragma once

#include <string>
#include <stdexcept>

#include "../common/misc.h"

class Texture
{
    struct TextureData
    {
        aiTexel *ai_texel_data;
        stbi_uc *stbi_image_data;
        int width;
        int height;
    };

public:
    Texture(const std::string &model_path,
            const std::string &model_dir,
            std::string texture_path,
            const aiScene *scene)
    {
        auto texture_data = get_image_data(model_dir, scene, texture_path);

        if (texture_data.ai_texel_data == nullptr && texture_data.stbi_image_data == nullptr)
        {
            throw std::runtime_error("Failed reading texture file '" + texture_path + "' in model file '" + model_path + "'");
        }

        glGenTextures(1, &_texture_id);
        glBindTexture(GL_TEXTURE_2D, _texture_id);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        if (texture_data.ai_texel_data != nullptr)
        {
            // Assimp uncompressed embedded textures are stored
            // in BGRA8888 format, but OpenGL stores in GL_RGBA8 format
            // GL_UNSIGNED_BYTE tells the hardware that the data is
            // integral, not float.
            glTexImage2D(GL_TEXTURE_2D,
                         0,
                         GL_RGBA8,
                         texture_data.width,
                         texture_data.height,
                         0,
                         GL_BGRA,
                         GL_UNSIGNED_BYTE,
                         texture_data.ai_texel_data);
        }
        else
        {
            // stb_image providees image data in GL_RGBA format
            glTexImage2D(GL_TEXTURE_2D,
                         0,
                         GL_RGBA8,
                         texture_data.width,
                         texture_data.height,
                         0,
                         GL_RGBA,
                         GL_UNSIGNED_BYTE,
                         texture_data.stbi_image_data);

            stbi_image_free(texture_data.stbi_image_data);
        }

        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    Texture(Texture const &) = delete;
    Texture &operator=(Texture const &) = delete;

    Texture(Texture const &&) = delete;
    Texture &operator=(Texture &&) = delete;

    ~Texture()
    {
        glDeleteTextures(1, &_texture_id);
    }

    GLuint get_texture_id() const
    {
        return _texture_id;
    }

private:
    GLuint _texture_id = 0;

    static TextureData get_image_data(const std::string &model_dir,
                                      const aiScene *scene,
                                      std::string &texture_path)
    {
        TextureData ret_val{nullptr, nullptr, 0, 0};

        auto embedded_texture = scene->GetEmbeddedTexture(texture_path.c_str());

        if (embedded_texture == nullptr)
        {
            const auto idx_last_slash_win = texture_path.rfind("\\");
            if (idx_last_slash_win != std::string::npos)
            {
                texture_path = texture_path.substr(idx_last_slash_win + 1);
            }
            const auto idx_last_slash_nix = texture_path.rfind("/");
            if (idx_last_slash_nix != std::string::npos)
            {
                texture_path = texture_path.substr(idx_last_slash_nix + 1);
            }

            int channels;

            ret_val.stbi_image_data = stbi_load((model_dir + texture_path).c_str(),
                                                &ret_val.width,
                                                &ret_val.height,
                                                &channels,
                                                STBI_rgb_alpha);
        }
        else if (embedded_texture->mHeight == 0)
        {
            // If embedded texture is present but height is 0, then
            // texture is compressed and the size of the compressed bytes
            // is mWidth.

            int channels = 0;
            ret_val.stbi_image_data = stbi_load_from_memory(reinterpret_cast<stbi_uc *>(embedded_texture->pcData),
                                                            static_cast<int>(embedded_texture->mWidth),
                                                            &ret_val.width,
                                                            &ret_val.height,
                                                            &channels,
                                                            STBI_rgb_alpha);
        }
        else
        {
            // Uncompressed embedded texture that can be used directly
            ret_val.ai_texel_data = embedded_texture->pcData;
        }

        return ret_val;
    }
};