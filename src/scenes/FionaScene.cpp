#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "Texture.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <fiona.h>

#include <glm/vec3.hpp>

#include <iterator>
#include <memory>
#include <utility>

std::unique_ptr<Scene> SceneFactory::createFiona()
{
    auto scene = std::make_unique<Scene>();

    scene->configureCamera(90.0f, 270.0f, glm::vec3(0.0f, 0.9f, 4.0f), 60.0f);

    Shader vertexShader(GL_VERTEX_SHADER, "shaders/textures/textured_unlit.vert");
    Shader fragmentShader(GL_FRAGMENT_SHADER, "shaders/textures/textured_unlit.frag");
    ShaderProgram& program = scene->addShaderProgram(vertexShader, fragmentShader, true, false);

    Model& model = scene->addModel(fiona, std::size(fiona), VertexFormat::PositionNormalUv);

    auto texture = std::make_shared<Texture>("models/textures/fiona.png");

    Material& material = scene->addMaterial();
    material.setColor(glm::vec3(1.0f));
    material.setUseVertexColor(false);
    material.setTexture(texture);

    DrawableObject& object = scene->addObject(model, program, material);

    auto transformation = std::make_unique<CompositeTransformation>();

    transformation->add(TransformationFactory::makeDynamicRotation(90.0f, 0.0f, 1.0f, 0.0f));

    object.setTransformation(std::move(transformation));

    addSkybox(*scene);

    ShaderProgram::unuse();
    return scene;
}
