#pragma once

#include <memory>
#include <string>
#include <vector>
#include <fstream>

#include "../common/Vec.h"
#include "../common/Color.h"
#include "Model.h"

// ReSharper disable once CppInconsistentNaming
class A3DBModel
{
public:
    static std::unique_ptr<Model> load(const std::string &file_name)
    {
        try
        {
            std::vector<Vec3f> vertices;
            std::vector<Vec3i> indices;
            std::vector<Color> triangle_colors;

            std::ifstream in_file(file_name);

            if (!in_file.good())
                return nullptr;

            while (!in_file.eof())
            {
                std::string object;
                in_file >> object;

                if (in_file.eof())
                    break;

                if (in_file.fail())
                    return nullptr;

                if (!std::strcmp(object.c_str(), "vertex"))
                {
                    float x, y, z;
                    in_file >> x >> y >> z;

                    if (in_file.fail())
                        return nullptr;

                    vertices.push_back({x, y, z});
                }

                if (!std::strcmp(object.c_str(), "triangle"))
                {
                    int x, y, z, r, g, b;
                    in_file >> x >> y >> z >> r >> g >> b;

                    if (in_file.fail())
                        return nullptr;

                    indices.push_back({x, y, z});

                    triangle_colors.push_back(Color::custom(
                        static_cast<uint8_t>(r),
                        static_cast<uint8_t>(g),
                        static_cast<uint8_t>(b)));
                }
            }

            std::vector<Triangle> triangles;
            for (size_t i = 0; i < indices.size(); ++i)
                triangles.push_back({indices[i], triangle_colors[i]});

            return std::make_unique<Model>(Model{vertices, triangles});
        }
        catch (...)
        {
            return nullptr;
        }
    }
};
