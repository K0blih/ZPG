#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "transformations/StaticTransformation.h"

#include <bushes.h>
#include <plain.h>
#include <sphere.h>
#include <tree.h>

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

#include <cstddef>
#include <iterator>
#include <memory>
#include <random>
#include <utility>
#include <vector>

std::unique_ptr<Scene> SceneFactory::createInstancedForest()
{
    auto scene = std::make_unique<Scene>();

    // Create and compile the vertex and fragment shaders
    Shader instancedVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/instanced.vert");
    Shader groundVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/ground.vert");
    Shader forestFragment(GL_FRAGMENT_SHADER, "shaders/unlit/forest/forest.frag");

    Shader basicVertex(GL_VERTEX_SHADER, "shaders/unlit/transform3D.vert");
    Shader constantFragment(GL_FRAGMENT_SHADER, "shaders/unlit/constant.frag");

    // Create and link the shader program
    ShaderProgram& vegetationProgram = scene->addShaderProgram(instancedVertex, forestFragment);
    ShaderProgram& groundProgram = scene->addShaderProgram(groundVertex, forestFragment);
    ShaderProgram& sunProgram = scene->addShaderProgram(basicVertex, constantFragment);

    Model& treeMesh = scene->addModel(tree, std::size(tree), VertexFormat::PositionNormal);
    Model& bushMesh = scene->addModel(bushes, std::size(bushes), VertexFormat::PositionNormal);
    Model& groundMesh = scene->addModel(plain, std::size(plain), VertexFormat::PositionNormal);
    Model& sphereMesh = scene->addModel(sphere, std::size(sphere), VertexFormat::PositionNormal);

    Material& forestMaterial = scene->addMaterial();
    forestMaterial.setUseVertexColor(true);
    Material& bushMaterial = scene->addMaterial();
    bushMaterial.setColor(glm::vec3(0.22f, 0.48f, 0.10f));
    Material& sunMaterial = scene->addMaterial();
    sunMaterial.setColor(glm::vec3(1.0f, 0.85f, 0.1f));

    DrawableObject& ground = scene->addObject(groundMesh, groundProgram, forestMaterial);

    auto groundTransformation = std::make_unique<StaticTransformation>();
    groundTransformation->translate(0.0f, -0.9f, -5.5f);
    groundTransformation->scale(5.5f, 1.0f, 5.5f);
    ground.setTransformation(std::move(groundTransformation));

    std::mt19937 generator(42);
    std::uniform_real_distribution<float> jitter(-0.35f, 0.35f);
    std::uniform_real_distribution<float> randomAngleDegrees(0.0f, 360.0f);
    std::uniform_real_distribution<float> randomTreeScale(0.18f, 0.28f);
    std::uniform_real_distribution<float> randomBushScale(0.7f, 1.3f);
    std::uniform_real_distribution<float> randomBushX(-5.0f, 5.0f);
    std::uniform_real_distribution<float> randomBushZ(-10.5f, -0.5f);

    std::vector<glm::mat4> treeMatrices(100);
    for (std::size_t i = 0; i < treeMatrices.size(); i++)
    {
        const float x = -4.5f + (i % 10) + jitter(generator);
        const float z = -1.0f - (i / 10) + jitter(generator);
		const float rotate = randomAngleDegrees(generator);
        const float scale = randomTreeScale(generator);

        StaticTransformation transform;
        transform.translate(x, -0.9f, z);
        transform.rotate(rotate, 0.0f, 1.0f, 0.0f);
        transform.scale(scale);
        treeMatrices[i] = transform.getMatrix(0.0);
    }
    treeMesh.setInstanceMatrices(treeMatrices);
    scene->addObject(treeMesh, vegetationProgram, forestMaterial);

    std::vector<glm::mat4> bushMatrices(400);
    for (glm::mat4& matrix : bushMatrices)
    {
        const float x = randomBushX(generator);
        const float z = randomBushZ(generator);
        const float rotate = randomAngleDegrees(generator);
        const float scale = randomBushScale(generator);

        StaticTransformation transform;
        transform.translate(x, -0.9f, z);
        transform.rotate(rotate, 0.0f, 1.0f, 0.0f);
        transform.scale(scale);
        matrix = transform.getMatrix(0.0);
    }
    bushMesh.setInstanceMatrices(bushMatrices);
    scene->addObject(bushMesh, vegetationProgram, bushMaterial);

    DrawableObject& sun = scene->addObject(sphereMesh, sunProgram, sunMaterial);

    auto sunTransformation = std::make_unique<StaticTransformation>();
    sunTransformation->translate(8.0f, 9.0f, -30.0f);
    sunTransformation->scale(3.5f);
    sun.setTransformation(std::move(sunTransformation));
    ShaderProgram::unuse();
    return scene;
}
