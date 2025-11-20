#include <fstream>
#include <iostream>

int main()
{
    try
    {
        auto file_name = "3DBenchy.stl";
        std::ifstream in_file( file_name, std::ios::binary );

        if( !in_file.good() ) return -1;

        // The first 80 bytes are a header, sometimes a comment or string
        char buffer[80];
        in_file.read(buffer, sizeof(buffer));
        std::string headerString(buffer, 80);
        std::cout << "Header string: '" << headerString << "'" << std::endl;

        // The next 4 bytes (32 bits, hence uint32_t) are the number of triangles
        uint32_t triangleCount;
        in_file.read(reinterpret_cast<char*>(&triangleCount), sizeof(triangleCount));
        std::cout << "Number of triangles: '" << triangleCount << "'" << std::endl;

        // Loop through the triangles, each one is 50 bytes
        // Each triangle has:
        //      Normal Vector - 3 Floats (x,y,z) * 4 Bytes/Float = 12 Bytes
        //      Three Vertices - 3 Vertices * 3 Floats (x,y,z) * 4 Bytes/Float = 36 Bytes
        //      Attribute - Used for metadata or color, usually 0, = 2 Bytes

        int indexCount = 0;

        for(uint32_t i = 0; i < triangleCount; i++)
            {
                in_file.read(buffer, 50); // Buffer now has the triangle in the first 50 bytes
                
                std::cout << "Triangle " << i << std::endl;

                // Vertex 1
                std::cout << "V1x" << *reinterpret_cast<float*>(buffer + 12) << std::endl;
                std::cout << "V1y" << *reinterpret_cast<float*>(buffer + 16) << std::endl;
                std::cout << "V1z" << *reinterpret_cast<float*>(buffer + 20) << std::endl << std::endl;

                // Vertex 2
                std::cout << "V2x" << *reinterpret_cast<float*>(buffer + 24) << std::endl;
                std::cout << "V2y" << *reinterpret_cast<float*>(buffer + 28) << std::endl;
                std::cout << "V2z" << *reinterpret_cast<float*>(buffer + 32) << std::endl << std::endl;
 
                // Vertex 3
                std::cout << "V3x" << *reinterpret_cast<float*>(buffer + 36) << std::endl;
                std::cout << "V3y" << *reinterpret_cast<float*>(buffer + 40) << std::endl;
                std::cout << "V3z" << *reinterpret_cast<float*>(buffer + 44) << std::endl << std::endl;

                indexCount += 3;
            }
    }
    catch (...)
    {
        return -1;
    }
    return 0;
}