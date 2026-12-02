#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "Texture.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <terrain.h>
#include <tree.h>

#include <glm/vec3.hpp>

#include <iterator>
#include <memory>
#include <utility>

std::unique_ptr<Scene> SceneFactory::createTerrain()
{
    auto scene = std::make_unique<Scene>();
    scene->configureCamera(110.0f, 270.0f, glm::vec3(0.0f, 4.0f, 8.0f), 60.0f);

    Shader vertex(GL_VERTEX_SHADER, "shaders/textures/textured_unlit.vert");
    Shader fragment(GL_FRAGMENT_SHADER, "shaders/textures/textured_unlit.frag");
    ShaderProgram& program = scene->addShaderProgram(vertex, fragment);

    Model& mesh = scene->addModel(terrain, std::size(terrain), VertexFormat::PositionNormalUv);
    Material& grass = scene->addMaterial();
    grass.setTexture(std::make_shared<Texture>("models/textures/grass.png"));
    DrawableObject& ground = scene->addObject(mesh, program, grass);

    ground.setTransformation(TransformationFactory::makeScale(0.1f));

    Shader treeVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/forest.vert");
    Shader treeFragment(GL_FRAGMENT_SHADER, "shaders/unlit/forest/forest.frag");
    ShaderProgram& treeProgram = scene->addShaderProgram(treeVertex, treeFragment);

    Model& treeMesh = scene->addModel(tree, std::size(tree), VertexFormat::PositionNormal);
    Material& treeMaterial = scene->addMaterial();

    const glm::vec3 startingTrees[] = {
        {-2.73f, 0.00f,  0.00f},
        { 2.73f, 0.00f,  0.00f},
        {-1.82f, 0.00f, -3.64f},
        { 0.91f, 0.00f, -2.73f},
        { 3.64f, 0.38f, -4.55f}
    };

    for (const glm::vec3& position : startingTrees)
    {
        DrawableObject& treeObject = scene->addObject(treeMesh, treeProgram, treeMaterial, true);
        auto transform = std::make_unique<CompositeTransformation>();
        transform->add(TransformationFactory::makeTranslation(position.x, position.y, position.z));
        transform->add(TransformationFactory::makeScale(0.22f));
        treeObject.setTransformation(std::move(transform));

        if (!scene->hasPlaceableModel())
        {
            scene->selectPlaceable(treeObject, 0.0);
        }
    }

    return scene;
}
