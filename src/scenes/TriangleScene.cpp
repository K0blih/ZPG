#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"

#include <iterator>
#include <memory>

std::unique_ptr<Scene> SceneFactory::createTriangle()
{
    auto scene = std::make_unique<Scene>();

    Shader vertex(GL_VERTEX_SHADER, "shaders/unlit/basic.vert");
    Shader fragment(GL_FRAGMENT_SHADER, "shaders/unlit/basic.frag");
    ShaderProgram& program = scene->addShaderProgram(vertex, fragment, false);

    const float triangle[] = {
        // Position             Color
        -0.5f, -0.5f, 0.0f,     1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, 0.0f,     0.0f, 1.0f, 0.0f,
         0.0f,  0.5f, 0.0f,     0.0f, 0.0f, 1.0f
    };

    Model& mesh = scene->addModel(triangle, std::size(triangle), VertexFormat::PositionColor);
    Material& material = scene->addMaterial();
    scene->addObject(mesh, program, material);

    ShaderProgram::unuse();
    return scene;
}
