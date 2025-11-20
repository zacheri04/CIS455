#include <iostream>

#include "common/misc.h"

int main( int argc, char* argv [] )
{
	if( SDL_Init( SDL_INIT_VIDEO ) < 0 )
	{
        std::cout << std::string( "could not initialize sdl2: " ) + SDL_GetError() + "\n" ;
        return -1 ;
    }

	Assimp::Importer importer ;
    importer.ReadFile( "",
            aiProcess_Triangulate
        |   aiProcess_FlipUVs
        |   aiProcess_JoinIdenticalVertices ) ;

    int width, height, channels ;
    stbi_load( "", &width, &height, &channels, 0 ) ;

	glm::scale( glm::translate(
		glm::mat4( 1.0f ), { 0.0f, 3.0f, -1.0f } ),
		{ 0.01f, 0.01f, 0.01f } ) ;
    glm::vec3 a ;
    glm::rotate( a, 0.0f, a ) ;

    if( ! glfwInit() )
    {
        glfwTerminate() ;
        std::cout << "GLFW initialization failed\n" ;
        return -1 ;
    }

    // Setup GLFW window properties
    // OpenGL version
    glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 3 ) ;
    glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 3 ) ;
    // Core Profile
    glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE ) ;
    // Allow Forward Compatibility
    glfwWindowHint( GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE ) ;

    glfwWindowHint( GLFW_RESIZABLE, GLFW_FALSE ) ;

    // Create the window
    const auto main_window = glfwCreateWindow( 640, 480, "", nullptr, nullptr ) ;

    if( ! main_window )
    {
        glfwTerminate() ;
        std::cout << "GLFW window creation failed\n"  ;
        return -1 ;
    }

    // Get Buffer Size information
    int buffer_width, buffer_height ;
    glfwGetFramebufferSize( main_window, &buffer_width, &buffer_height ) ;

    // Set context for GLEW to use
    glfwMakeContextCurrent( main_window ) ;

    // Allow modern extension features
    glewExperimental = GL_TRUE ;

    if( glewInit() != GLEW_OK )
    {
        glfwDestroyWindow( main_window ) ;
        glfwTerminate() ;
        std::cout << "GLEW initialization failed\n" ;
        return -1 ;
    }

    glEnable( GL_DEPTH_TEST ) ;

    // Setup Viewport size
    glViewport( 0, 0, buffer_width, buffer_height ) ;

	std::cout << "Hello Everyone.\n" ;

    while( ! glfwWindowShouldClose( main_window ) )
    {
        glfwPollEvents() ;
    }

    std::cout << "Goodbye Everyone.\n" ;

    glfwDestroyWindow( main_window ) ;
    glfwTerminate() ;
    SDL_Quit() ;

	return 0 ;
}
