#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <bushes.h>
#include <clock.h>
#include <plain.h>
#include <sphere.h>
#include <tree.h>

#include <glm/vec3.hpp>

#include <iterator>
#include <memory>
#include <random>
#include <utility>

std::unique_ptr<Scene> SceneFactory::createForest()
{
    auto scene = std::make_unique<Scene>();
    scene->configureCamera(90.0f, 270.0f, glm::vec3(0.0f, 1.0f, 3.0f), 60.0f);

    Shader treeVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/forest.vert");
    Shader bushVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/bush.vert");
    Shader groundVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/ground.vert");
    Shader forestFragment(GL_FRAGMENT_SHADER, "shaders/unlit/forest/forest.frag");

    Shader clockVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/clock.vert");
    Shader basicVertex(GL_VERTEX_SHADER, "shaders/unlit/transform3D.vert");
    Shader constantFragment(GL_FRAGMENT_SHADER, "shaders/unlit/constant.frag");

    ShaderProgram& treeProgram = scene->addShaderProgram(treeVertex, forestFragment);
    ShaderProgram& bushProgram = scene->addShaderProgram(bushVertex, forestFragment);
    ShaderProgram& groundProgram = scene->addShaderProgram(groundVertex, forestFragment);
    ShaderProgram& clockProgram = scene->addShaderProgram(clockVertex, constantFragment);
    ShaderProgram& sunProgram = scene->addShaderProgram(basicVertex, constantFragment);

    Model& treeMesh = scene->addModel(tree, std::size(tree), VertexFormat::PositionNormal);
    Model& bushMesh = scene->addModel(bushes, std::size(bushes), VertexFormat::PositionNormal);
	Model& groundMesh = scene->addModel(plain, std::size(plain), VertexFormat::PositionNormal);
	Model& clockMesh = scene->addModel(clockModel, std::size(clockModel), VertexFormat::PositionNormalColor);
    Model& sphereMesh = scene->addModel(sphere, std::size(sphere), VertexFormat::PositionNormal);

    Material& forestMaterial = scene->addMaterial();
    forestMaterial.setUseVertexColor(true);
    Material& sunMaterial = scene->addMaterial();
    sunMaterial.setColor(glm::vec3(1.0f, 0.85f, 0.1f));

    DrawableObject& ground = scene->addObject(groundMesh, groundProgram, forestMaterial);

    auto groundTransformation = std::make_unique<CompositeTransformation>();
    groundTransformation->add(TransformationFactory::makeTranslation(0.0f, 0.0f, -5.0f));
    groundTransformation->add(TransformationFactory::makeScale(6.0f, 1.0f, 7.0f));

    ground.setTransformation(std::move(groundTransformation));

    std::mt19937 generator(42);
    std::uniform_real_distribution<float> jitter(-0.2f, 0.2f);
    std::uniform_real_distribution<float> randomAngleDegrees(0.0f, 360.0f);
    std::uniform_real_distribution<float> randomTreeScale(0.18f, 0.28f);
    std::uniform_real_distribution<float> randomBushScale(0.7f, 1.3f);
    std::uniform_real_distribution<float> randomBushX(-5.0f, 5.0f);
    std::uniform_real_distribution<float> randomBushZ(-10.0f, -1.0f);

    // 80 trees
    for (int i = 0; i < 80; i++)
    {
        DrawableObject& treeObject = scene->addObject(treeMesh, treeProgram, forestMaterial);

        const float x = -4.5f + (i % 10) + jitter(generator);
        const float z = -1.0f - (i / 10) * 1.25f + jitter(generator);

        auto transformation = std::make_unique<CompositeTransformation>();

        transformation->add(TransformationFactory::makeTranslation(x, 0.0f, z));
        transformation->add(TransformationFactory::makeRotation(randomAngleDegrees(generator), 0.0f, 1.0f, 0.0f));
        transformation->add(TransformationFactory::makeScale(randomTreeScale(generator)));

        treeObject.setTransformation(std::move(transformation));
    }

    // 24 bushes
    for (int i = 0; i < 24; i++)
    {
        DrawableObject& bushObject = scene->addObject(bushMesh, bushProgram, forestMaterial);

        const float x = randomBushX(generator);
        const float z = randomBushZ(generator);
        const float scale = randomBushScale(generator);

        auto transformation = std::make_unique<CompositeTransformation>();

        transformation->add(TransformationFactory::makeTranslation(x, 0.0f, z));
        transformation->add(TransformationFactory::makeRotation(randomAngleDegrees(generator), 0.0f, 1.0f, 0.0f));
        transformation->add(TransformationFactory::makeScale(scale));

        bushObject.setTransformation(std::move(transformation));
    }

    // 2 clocks
    for (int i = 0; i < 2; i++)
    {
        DrawableObject& clockObject = scene->addObject(clockMesh, clockProgram, forestMaterial);

        const float x = (i == 0) ? 0.0f : 2.0f;
        const float z = (i == 0) ? -3.0f : -8.0f;
        const float angleDegrees = (i == 0) ? 10.0f : -20.0f;
        const float scale = (i == 0) ? 0.18f : 0.22f;

        auto transformation = std::make_unique<CompositeTransformation>();

        transformation->add(TransformationFactory::makeTranslation(x, scale, z));
        transformation->add(TransformationFactory::makeRotation(angleDegrees, 0.0f, 1.0f, 0.0f));
        transformation->add(TransformationFactory::makeScale(scale, scale, -scale));

        clockObject.setTransformation(std::move(transformation));
    }

    DrawableObject& sun = scene->addObject(sphereMesh, sunProgram, sunMaterial);

    auto translation = TransformationFactory::makeTranslation(8.0f, 10.0f, -30.0f);
    auto scale = TransformationFactory::makeScale(3.5f);

    auto transformation = std::make_unique<CompositeTransformation>();
    transformation->add(std::move(translation));
    transformation->add(std::move(scale));

    sun.setTransformation(std::move(transformation));
    ShaderProgram::unuse();
    return scene;
}
