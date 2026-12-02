#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "Texture.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <EB408.h>
#include <desk.h>
#include <door.h>
#include <whiteboard.h>

#include <glm/vec3.hpp>

#include <iterator>
#include <memory>
#include <utility>

std::unique_ptr<Scene> SceneFactory::createClassroom()
{
    auto scene = std::make_unique<Scene>();

    scene->configureCamera(90.0f, 205.0f, glm::vec3(0.5f, 1.65f, 5.8f), 65.0f);

    Shader vertexShader(GL_VERTEX_SHADER, "shaders/textures/textured_unlit.vert");
    Shader fragmentShader(GL_FRAGMENT_SHADER, "shaders/textures/textured_unlit.frag");
    ShaderProgram& program = scene->addShaderProgram(vertexShader, fragmentShader, true, false);

    Model& roomModel = scene->addModel(EB408, std::size(EB408), VertexFormat::PositionNormalUv);
    Material& roomMaterial = scene->addMaterial();
    roomMaterial.setTexture(std::make_shared<Texture>("models/textures/EB408.png", Texture::Mipmaps::Disabled));
    scene->addObject(roomModel, program, roomMaterial);

    Model& boardModel = scene->addModel(whiteboard, std::size(whiteboard), VertexFormat::PositionNormalUv);
    Material& boardMaterial = scene->addMaterial();
    boardMaterial.setTexture(std::make_shared<Texture>("models/textures/whiteboard.png"));
    DrawableObject& boardObject = scene->addObject(boardModel, program, boardMaterial);

    auto boardTransformation = std::make_unique<CompositeTransformation>();
    boardTransformation->add(TransformationFactory::makeTranslation(-3.8f, 0.0f, 3.6f));
    boardTransformation->add(TransformationFactory::makeRotation(-1.0f, 0.0f, 1.0f, 0.0f));
    boardObject.setTransformation(std::move(boardTransformation));

    Model& doorModel = scene->addModel(door, std::size(door), VertexFormat::PositionNormalUv);
    Material& doorMaterial = scene->addMaterial();
    doorMaterial.setTexture(std::make_shared<Texture>("models/textures/door.png"));
    DrawableObject& doorObject = scene->addObject(doorModel, program, doorMaterial);

    auto doorTransformation = std::make_unique<CompositeTransformation>();

    doorTransformation->add(TransformationFactory::makeTranslation(-2.38f, -0.01f, 7.82f));
    doorTransformation->add(TransformationFactory::makeRotation(-1.0f, 0.0f, 1.0f, 0.0f));
    doorTransformation->add(TransformationFactory::makeScale(1.11f, 1.05f, 1.0f));
    doorObject.setTransformation(std::move(doorTransformation));

    Model& deskModel = scene->addModel(desk, std::size(desk), VertexFormat::PositionNormalUv);
    Material& deskMaterial = scene->addMaterial();
    deskMaterial.setTexture(std::make_shared<Texture>("models/textures/desk.png"));
    DrawableObject& deskObject = scene->addObject(deskModel, program, deskMaterial, true);

    auto deskTransformation = std::make_unique<CompositeTransformation>();
    deskTransformation->add(TransformationFactory::makeTranslation(-2.5f, 0.02f, 1.5f));
    deskTransformation->add(TransformationFactory::makeRotation(180.0f, 0.0f, 1.0f, 0.0f));
    deskObject.setTransformation(std::move(deskTransformation));

    addSkybox(*scene);

    ShaderProgram::unuse();
    return scene;
}
