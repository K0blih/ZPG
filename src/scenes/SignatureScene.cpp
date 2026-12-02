#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <CHO0289.h>

#include <iterator>
#include <memory>
#include <utility>

std::unique_ptr<Scene> SceneFactory::createSignature()
{
    auto scene = std::make_unique<Scene>();

    // Create and compile the vertex and fragment shaders
    Shader vertex(GL_VERTEX_SHADER, "shaders/unlit/basic.vert");
    Shader fragment(GL_FRAGMENT_SHADER, "shaders/unlit/constant.frag");

    // Create and link the shader program
    ShaderProgram& program = scene->addShaderProgram(vertex, fragment, false);

    Model& loginMesh = scene->addModel(cho0289, std::size(cho0289), VertexFormat::PositionNormal);

    Material& signatureMaterial = scene->addMaterial();
    DrawableObject& loginObject = scene->addObject(loginMesh, program, signatureMaterial);

    auto translation = TransformationFactory::makeTranslation(0.83f, -0.95f, 0.0f);

    auto scale = TransformationFactory::makeScale(0.15f);

    auto transformation = std::make_unique<CompositeTransformation>();
    transformation->add(std::move(translation));
    transformation->add(std::move(scale));

    loginObject.setTransformation(std::move(transformation));

    ShaderProgram::unuse();
    return scene;
}
