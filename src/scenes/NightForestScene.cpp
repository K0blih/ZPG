#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "Texture.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <bushes.h>
#include <plain_uv.h>
#include <sphere.h>
#include <tree.h>

#include <glm/vec3.hpp>

#include <iterator>
#include <memory>
#include <random>
#include <utility>
#include <vector>

std::unique_ptr<Scene> SceneFactory::createNightForest()
{
    auto scene = std::make_unique<Scene>();

    scene->configureCamera(99.0f, 270.0f, glm::vec3(0.0f, 0.75f, 1.7f), 60.0f);

    const glm::vec3 fireflyColor(1.0f, 0.95f, 0.55f);
    Light& moon = scene->addLight(LightType::Directional);
    moon.setDirection(glm::vec3(-0.3f, -1.0f, -0.2f));
    moon.setColor(glm::vec3(0.108f, 0.144f, 0.240f));
    scene->addFlashlight();

    Shader vertex(GL_VERTEX_SHADER, "shaders/lighting/lighting.vert");
    Shader treeVertex(GL_VERTEX_SHADER, "shaders/lighting/forest_lit.vert");
    Shader groundVertex(GL_VERTEX_SHADER, "shaders/lighting/textured_lighting.vert");
    Shader phongFragment(GL_FRAGMENT_SHADER, "shaders/lighting/multi_light/phong.frag");
    Shader texturedPhong(GL_FRAGMENT_SHADER, "shaders/lighting/multi_light/textured_phong.frag");
    Shader constantFragment(GL_FRAGMENT_SHADER, "shaders/unlit/constant.frag");

    ShaderProgram& bushProgram = scene->addShaderProgram(vertex, phongFragment, true, true);
    ShaderProgram& groundProgram = scene->addShaderProgram(groundVertex, texturedPhong, true, true);
    ShaderProgram& treeProgram = scene->addShaderProgram(treeVertex, phongFragment, true, true);
    ShaderProgram& fireflyProgram = scene->addShaderProgram(vertex, constantFragment);

    Material& treeMaterial = scene->addMaterial();
    treeMaterial.setUseVertexColor(true);
    treeMaterial.setAmbientStrength(0.015f);
    treeMaterial.setSpecularStrength(0.1f);
    treeMaterial.setShininess(16.0f);

    Material& bushMaterial = scene->addMaterial();
    bushMaterial.setColor(glm::vec3(0.12f, 0.32f, 0.10f));
    bushMaterial.setAmbientStrength(0.015f);
    bushMaterial.setSpecularStrength(0.08f);
    bushMaterial.setShininess(8.0f);

    Material& groundMaterial = scene->addMaterial();
    groundMaterial.setTexture(std::make_shared<Texture>("models/textures/grass.png"));
    groundMaterial.setAmbientStrength(0.015f);
    groundMaterial.setSpecularStrength(0.05f);
    groundMaterial.setShininess(8.0f);

    Material& fireflyMaterial = scene->addMaterial();
    fireflyMaterial.setColor(fireflyColor);

    Model& treeMesh = scene->addModel(tree, std::size(tree), VertexFormat::PositionNormal);
    Model& bushMesh = scene->addModel(bushes, std::size(bushes), VertexFormat::PositionNormal);
    Model& groundMesh = scene->addModel(plain_uv, std::size(plain_uv), VertexFormat::PositionNormalUv);
    Model& fireflyMesh = scene->addModel(sphere, std::size(sphere), VertexFormat::PositionNormal);

    DrawableObject& ground = scene->addObject(groundMesh, groundProgram, groundMaterial);
    auto groundTransform = std::make_unique<CompositeTransformation>();
    groundTransform->add(TransformationFactory::makeTranslation(0.0f, -0.9f, -5.0f));
    groundTransform->add(TransformationFactory::makeScale(6.0f, 1.0f, 7.0f));
    ground.setTransformation(std::move(groundTransform));

    std::mt19937 generator(42);
    std::uniform_real_distribution<float> jitter(-0.20f, 0.20f);
    std::uniform_real_distribution<float> randomAngleDegrees(0.0f, 360.0f);
    std::uniform_real_distribution<float> randomTreeScale(0.18f, 0.28f);
    std::uniform_real_distribution<float> randomBushScale(0.7f, 1.3f);
    std::uniform_real_distribution<float> randomBushX(-4.8f, 4.8f);
    std::uniform_real_distribution<float> randomBushZ(-10.0f, -0.8f);

    // 80 trees
    for (int i = 0; i < 80; i++)
    {
        DrawableObject& treeObject = scene->addObject(treeMesh, treeProgram, treeMaterial);

        const float x = -4.5f + (i % 10) + jitter(generator);
        const float z = -1.0f - (i / 10) * 1.25f + jitter(generator);

        auto transformation = std::make_unique<CompositeTransformation>();

        transformation->add(TransformationFactory::makeTranslation(x, -0.9f, z));
        transformation->add(TransformationFactory::makeRotation(randomAngleDegrees(generator), 0.0f, 1.0f, 0.0f));
        transformation->add(TransformationFactory::makeScale(randomTreeScale(generator)));

        treeObject.setTransformation(std::move(transformation));
    }

    // 24 bushes
    for (int i = 0; i < 24; i++)
    {
        DrawableObject& bushObject = scene->addObject(bushMesh, bushProgram, bushMaterial);

        const float x = randomBushX(generator);
        const float z = randomBushZ(generator);
        const float scale = randomBushScale(generator);

        auto transformation = std::make_unique<CompositeTransformation>();

        transformation->add(TransformationFactory::makeTranslation(x, -0.9f, z));
        transformation->add(TransformationFactory::makeRotation(randomAngleDegrees(generator), 0.0f, 1.0f, 0.0f));
        transformation->add(TransformationFactory::makeScale(scale));

        bushObject.setTransformation(std::move(transformation));
    }

    const glm::vec3 fireflyCenters[] = {
        { 0.1f, 0.45f, -0.3f},
        {-1.2f, 0.35f, -2.5f},
        { 1.3f, 0.55f, -3.8f},
        {-2.1f, 0.25f, -5.1f},
        { 0.2f, 0.70f, -6.4f},
        { 2.0f, 0.40f, -7.8f}
    };

    std::uniform_real_distribution<float> randomRadius(0.25f, 0.65f);
    std::uniform_real_distribution<float> randomTilt(-40.0f, 40.0f);
    std::uniform_real_distribution<double> randomSecondsPerArc(4.0, 8.0);

    for (const glm::vec3& center : fireflyCenters)
    {
        Light& point = scene->addLight(LightType::Point);
        point.setColor(fireflyColor);
        point.setAttenuation(1.0f, 0.7f, 1.8f);

        DrawableObject& firefly = scene->addObject(fireflyMesh, fireflyProgram, fireflyMaterial);
		firefly.enablePauseOnClick();
        firefly.attachLight(point);

        const float radius = randomRadius(generator);
        const float tilt = randomTilt(generator);
        const double secondsPerArc = randomSecondsPerArc(generator);

        const std::vector<glm::vec3> points = {
            { radius, 0.0f,    0.0f},
            { radius, 0.0f, -radius},
            {-radius, 0.0f, -radius},
            {-radius, 0.0f,    0.0f},  // Shared endpoint of the two arcs.
            {-radius, 0.0f,  radius},
            { radius, 0.0f,  radius},
            { radius, 0.0f,    0.0f}
        };

        auto orbit = std::make_unique<CompositeTransformation>();
        orbit->add(TransformationFactory::makeTranslation(center.x, center.y, center.z));
        orbit->add(TransformationFactory::makeRotation(tilt, 1.0f, 0.0f, 0.0f));
        orbit->add(TransformationFactory::makeBezierPath(points, secondsPerArc));
        orbit->add(TransformationFactory::makeScale(0.055f));
        firefly.setTransformation(std::move(orbit));
    }

    ShaderProgram::unuse();
    return scene;
}
