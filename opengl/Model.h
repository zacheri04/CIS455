#pragma once

#include <memory>
#include <string>
#include <vector>

#include "../common/misc.h"
#include "Mesh.h"
#include "Shader.h"
#include "Texture.h"

class Model
{
public:
    Model(const std::string &model_dir, const std::string &model_file) : _transform(glm::mat4(1.0))
    {
        Assimp::Importer importer;

        const aiScene *scene = importer.ReadFile(model_dir + model_file,
                                                 aiProcess_Triangulate |
                                                     aiProcess_FlipUVs |
                                                     aiProcess_JoinIdenticalVertices |
                                                     aiProcess_GenSmoothNormals);

        if (scene == nullptr)
        {
            std::cout << "NULLPTR" << std::endl;
            std::cout << "ASSIMP ERROR: " << importer.GetErrorString() << std::endl;
            std::cout << "Attempted path: " << model_dir << model_file << std::endl;
        }

        std::cout << model_dir << model_file << std::endl;

        std::vector<GLint>
            material_to_texture_id(scene->mNumMaterials, -1);
        for (size_t i = 0; i < scene->mNumMaterials; i++)
        {
            aiMaterial *mat = scene->mMaterials[i];

            if (mat->GetTextureCount(aiTextureType_DIFFUSE) > 0)
            {
                aiString path;
                if (mat->GetTexture(aiTextureType_DIFFUSE, 0, &path) == AI_SUCCESS)
                {
                    _textures.push_back(std::make_unique<Texture>(model_file, model_dir, path.C_Str(), scene));
                    material_to_texture_id[i] = static_cast<GLuint>(_textures.back()->get_texture_id());
                }
            }
        }

        load_node(scene, scene->mRootNode, material_to_texture_id);
    }

    void set_transform(const glm::mat4 &transform)
    {
        _transform = transform;
    }

    void render(const Shader &shader) const
    {
        shader.use();
        shader.set_model_uniform(_transform);

        for (auto &m : _meshes)
        {
            shader.set_mesh_uniform(m->get_has_texture());
            m->render(shader);
        }
    }

private:
    std::vector<std::unique_ptr<Mesh>> _meshes;
    std::vector<std::unique_ptr<Texture>> _textures;
    glm::mat4 _transform;

    void load_node(const aiScene *scene, const aiNode *node, const std::vector<GLint> &material_to_texture_id)
    {
        for (size_t i = 0; i < node->mNumMeshes; i++)
        {
            _meshes.push_back(load_mesh(scene, scene->mMeshes[node->mMeshes[i]], material_to_texture_id));
        }

        for (size_t i = 0; i < node->mNumChildren; i++)
        {
            load_node(scene, node->mChildren[i], material_to_texture_id);
        }
    }

    static std::unique_ptr<Mesh> load_mesh(const aiScene *scene, const aiMesh *mesh, const std::vector<GLint> &material_to_texture_id)
    {
        auto texture_id = material_to_texture_id[mesh->mMaterialIndex];

        std::vector<uint32_t> indices;
        indices.reserve(mesh->mNumFaces * 3LL);
        for (size_t i = 0; i < mesh->mNumFaces; i++)
        {
            auto &face = mesh->mFaces[i];
            for (size_t j = 0; j < face.mNumIndices; j++)
            {
                indices.push_back(face.mIndices[j]);
            }
        }

        bool has_texture = false;

        if (texture_id >= 0 && mesh->mTextureCoords[0] != nullptr)
        {
            has_texture = true;
        }

        auto vertex_array_size = mesh->mNumVertices * 12;

        std::vector<float> vertex_data(vertex_array_size);
        for (size_t i = 0; i < mesh->mNumVertices; i++)
        {
            vertex_data[i * 12] = mesh->mVertices[i].x;
            vertex_data[i * 12 + 1] = mesh->mVertices[i].y;
            vertex_data[i * 12 + 2] = mesh->mVertices[i].z;

            vertex_data[i * 12 + 3] = mesh->mNormals[i].x;
            vertex_data[i * 12 + 4] = mesh->mNormals[i].y;
            vertex_data[i * 12 + 5] = mesh->mNormals[i].z;

            aiColor4D ai_diffuse;
            if (AI_SUCCESS == aiGetMaterialColor(scene->mMaterials[mesh->mMaterialIndex], AI_MATKEY_COLOR_DIFFUSE, &ai_diffuse))
            {
                vertex_data[i * 12 + 6] = ai_diffuse.r;
                vertex_data[i * 12 + 7] = ai_diffuse.g;
                vertex_data[i * 12 + 8] = ai_diffuse.b;
                vertex_data[i * 12 + 9] = ai_diffuse.a;
            }

            if (has_texture)
            {
                vertex_data[i * 12 + 10] = mesh->mTextureCoords[0][i].x;
                vertex_data[i * 12 + 11] = mesh->mTextureCoords[0][i].y;
            }
        }

        return std::make_unique<Mesh>(vertex_data.data(), indices.data(), vertex_data.size(), indices.size(), has_texture, texture_id);
    }
};