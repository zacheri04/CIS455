#pragma once

#include <memory>
#include <string>
#include <vector>
#include <fstream>

#include "../common/Vec.h"
#include "../common/Color.h"
#include "Model.h"

class STLModel
{
public:
    static std::unique_ptr<Model> load( const std::string& file_name )
    {
        try
        {
            std::vector<Vec3f> vertices        ;
            std::vector<Vec3i> indices         ;
            std::vector<Color> triangle_colors ;
            std::vector<Triangle> triangles ;

            // This switches ifstream to binary mode
            std::ifstream in_file( file_name, std::ios::binary ) ;

            if( !in_file.good() )
                return nullptr ;

            // Size of 80 Bytes because this is the largest byte size we'll need
            char buffer[80];
            // Skip the header
            in_file.read(buffer, sizeof(buffer));

            // Next 4 bytes is the count of triangles we have
            uint32_t triangleCount;
            in_file.read(reinterpret_cast<char*>(&triangleCount), sizeof(triangleCount));

            // Loop through the triangles, each one is 50 bytes
            // Each triangle has:
            //      Normal Vector - 3 Floats (x,y,z) * 4 Bytes/Float = 12 Bytes
            //      Three Vertices - 3 Vertices * 3 Floats (x,y,z) * 4 Bytes/Float = 36 Bytes
            //      Attribute - Used for metadata or color, usually 0, = 2 Bytes

            int indexCount = 0;

            char triBuffer[50];

            for (uint32_t i = 0; i < triangleCount; i++) {
                in_file.read(triBuffer, sizeof(triBuffer));
                if (!in_file) return nullptr; // fail-safe

                Vec3f v[3];
                for (int j = 0; j < 3; j++) {
                    float x, y, z;
                    std::memcpy(&x, triBuffer + 12 + j*12, 4);
                    std::memcpy(&y, triBuffer + 12 + j*12 + 4, 4);
                    std::memcpy(&z, triBuffer + 12 + j*12 + 8, 4);
                    v[j] = {x, y, z};
                    vertices.push_back(v[j]);
                }

                indices.push_back({indexCount, indexCount + 1, indexCount + 2});
                indexCount += 3;

                triangle_colors.push_back(Color::blue);
                triangles.push_back({indices[i], Color::blue});
            }

            return std::make_unique<Model>( Model{ vertices, triangles } ) ;
        }
        catch( ... )
        {
            return nullptr ;
        }
    }
};