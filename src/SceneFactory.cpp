#include "SceneFactory.h"
#include "Texture.h"
#include "Scene.h"
#include "Shader.h"
#include "transformations/TransformationFactory.h"
#include "transformations/CompositeTransformation.h"

#include <glm/gtc/matrix_transform.hpp>

#include <clock.h>
#include <sphere.h>
#include <bushes.h>
#include <tree.h>
#include <CHO0289.h>
#include <sun.h>
#include <earth.h>
#include <moon.h>
#include <plain.h>
#include <plain_uv.h>
#include <rocket.h>
#include <terrain.h>
#include <fiona.h>
#include <EB408.h>
#include <door.h>
#include <desk.h>
#include <whiteboard.h>
#include <skybox.h>

#include <iterator>
#include <array>
#include <memory>
#include <utility>
#include <random>
#include <algorithm>
#include <stdexcept>
#include <vector>

void SceneFactory::addSkybox(Scene& scene)
{
    Shader skyVertex(GL_VERTEX_SHADER, "shaders/skybox/skybox.vert");
    Shader skyFragment(GL_FRAGMENT_SHADER, "shaders/skybox/skybox.frag");
    ShaderProgram& skyProgram = scene.addShaderProgram(skyVertex, skyFragment, true, false);
    Model& skyModel = scene.addModel(skybox, std::size(skybox), VertexFormat::PositionNormalUv);

    const std::array<const char*, 6> faces = {
        "models/textures/cubemap/posx.jpg",
        "models/textures/cubemap/negx.jpg",
        "models/textures/cubemap/posy.jpg",
        "models/textures/cubemap/negy.jpg",
        "models/textures/cubemap/posz.jpg",
        "models/textures/cubemap/negz.jpg"
    };

    Material& skyMaterial = scene.addMaterial();
    skyMaterial.setTexture(std::make_shared<Texture>(faces));
    scene.setSkybox(skyModel, skyProgram, skyMaterial);
}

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

std::unique_ptr<Scene> SceneFactory::createForest()
{
    auto scene = std::make_unique<Scene>();

    // Create and compile the vertex and fragment shaders
    Shader treeVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/forest.vert");
    Shader bushVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/bush.vert");
    Shader groundVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/ground.vert");
    Shader forestFragment(GL_FRAGMENT_SHADER, "shaders/unlit/forest/forest.frag");

    Shader clockVertex(GL_VERTEX_SHADER, "shaders/unlit/forest/clock.vert");
    Shader basicVertex(GL_VERTEX_SHADER, "shaders/unlit/transform3D.vert");
    Shader constantFragment(GL_FRAGMENT_SHADER, "shaders/unlit/constant.frag");

    // Create and link the shader program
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
    groundTransformation->add(TransformationFactory::makeTranslation(0.0f, -0.9f, -5.0f));
    groundTransformation->add(TransformationFactory::makeScale(6.0f, 1.0f, 7.0f));

    ground.setTransformation(std::move(groundTransformation));

    std::mt19937 generator(42);
    std::uniform_real_distribution<float> jitter(-0.20f, 0.20f);
    std::uniform_real_distribution<float> randomAngleDegrees(0.0f, 360.0f);
    std::uniform_real_distribution<float> randomTreeScale(0.18f, 0.28f);
    std::uniform_real_distribution<float> randomBushScale(0.7f, 1.3f);
    std::uniform_real_distribution<float> randomBushX(-4.8f, 4.8f);
    std::uniform_real_distribution<float> randomBushZ(-10.0f, -0.8f);

    // 80 trees with random positions, rotations and scales.
    for (int i = 0; i < 80; i++)
    {
        DrawableObject& treeObject = scene->addObject(treeMesh, treeProgram, forestMaterial);

        const float x = -4.5f + (i % 10) + jitter(generator);
        const float z = -1.0f - (i / 10) * 1.25f + jitter(generator);

        auto transformation = std::make_unique<CompositeTransformation>();

        transformation->add(TransformationFactory::makeTranslation(x, -0.9f, z));
        transformation->add(TransformationFactory::makeRotation(randomAngleDegrees(generator), 0.0f, 1.0f, 0.0f));
        transformation->add(TransformationFactory::makeScale(randomTreeScale(generator)));

        treeObject.setTransformation(std::move(transformation));
    }

    // 24 bushes spread across the ground.
    for (int i = 0; i < 24; i++)
    {
        DrawableObject& bushObject = scene->addObject(bushMesh, bushProgram, forestMaterial);

        const float x = randomBushX(generator);
        const float z = randomBushZ(generator);
        const float scale = randomBushScale(generator);

        auto transformation = std::make_unique<CompositeTransformation>();

        transformation->add(TransformationFactory::makeTranslation(x, -0.9f, z));
        transformation->add(TransformationFactory::makeRotation(randomAngleDegrees(generator), 0.0f, 1.0f, 0.0f));
        transformation->add(TransformationFactory::makeScale(scale));

        bushObject.setTransformation(std::move(transformation));
    }

    // 2 clocks
    for (int i = 0; i < 2; i++)
    {
        DrawableObject& clockObject = scene->addObject(clockMesh, clockProgram, forestMaterial);

        const float x = (i == 0) ? 0.0f : 2.0f;
        const float z = (i == 0) ? -3.0f : -7.9f;
        const float angleDegrees = (i == 0) ? 10.0f : -20.0f;
        const float scale = (i == 0) ? 0.18f : 0.22f;

        auto transformation = std::make_unique<CompositeTransformation>();

        transformation->add(TransformationFactory::makeTranslation(x, -0.9f + scale, z));
        transformation->add(TransformationFactory::makeRotation(angleDegrees, 0.0f, 1.0f, 0.0f));
        transformation->add(TransformationFactory::makeScale(scale, scale, -scale));

        clockObject.setTransformation(std::move(transformation));
    }

    DrawableObject& sun = scene->addObject(sphereMesh, sunProgram, sunMaterial);

    // Place a larger sun above and beyond the forest.
    auto translation = TransformationFactory::makeTranslation(8.0f, 9.0f, -30.0f);
    auto scale = TransformationFactory::makeScale(3.5f);

    auto transformation = std::make_unique<CompositeTransformation>();
    transformation->add(std::move(translation));
    transformation->add(std::move(scale));

    sun.setTransformation(std::move(transformation));
    ShaderProgram::unuse();
    return scene;
}

std::unique_ptr<Scene> SceneFactory::createSolarSystem()
{
    auto scene = std::make_unique<Scene>();

	Shader vertex(GL_VERTEX_SHADER, "shaders/unlit/transform3D.vert");
	Shader basicFragment(GL_FRAGMENT_SHADER, "shaders/unlit/basic.frag");

	ShaderProgram& basic = scene->addShaderProgram(vertex, basicFragment);

	Model& sunMesh = scene->addModel(sun, std::size(sun), VertexFormat::PositionColorNormal);
    Model& moonMesh = scene->addModel(moon, std::size(moon), VertexFormat::PositionColorNormal);
    Model& earthMesh = scene->addModel(earth, std::size(earth), VertexFormat::PositionColorNormal);

    Material& planetMaterial = scene->addMaterial();
    planetMaterial.setUseVertexColor(true);

	DrawableObject& sunObject = scene->addObject(sunMesh, basic, planetMaterial);
	DrawableObject& moonObject = scene->addObject(moonMesh, basic, planetMaterial);
	DrawableObject& earthObject = scene->addObject(earthMesh, basic, planetMaterial);

    // Sun rotates around its own axis.
    auto sunRotation = TransformationFactory::makeDynamicRotation(30.0f, 0.0f, 1.0f, 0.0f);
    auto sunScale = TransformationFactory::makeScale(0.2f);

    auto sunTransformation = std::make_unique<CompositeTransformation>();
    sunTransformation->add(std::move(sunRotation));
    sunTransformation->add(std::move(sunScale));

    sunObject.setTransformation(std::move(sunTransformation));

    const float earthOrbitDegreesPerSecond = 20.0f;
    const float earthOrbitRadius = 0.55f;

    // Earth orbits the Sun in the XY plane and rotates around its own axis.
    auto earthOrbit = TransformationFactory::makeDynamicRotation(earthOrbitDegreesPerSecond, 0.0f, 1.0f, 0.0f);
    auto earthTranslation = TransformationFactory::makeTranslation(earthOrbitRadius, 0.0f, 0.0f);
    auto earthRotation = TransformationFactory::makeDynamicRotation(70.0f, 0.0f, 1.0f, 0.0f);
    auto earthScale = TransformationFactory::makeScale(0.1f);

    auto earthTransformation = std::make_unique<CompositeTransformation>();
    earthTransformation->add(std::move(earthOrbit));
    earthTransformation->add(std::move(earthTranslation));
    earthTransformation->add(std::move(earthRotation));
    earthTransformation->add(std::move(earthScale));

    earthObject.setTransformation(std::move(earthTransformation));

    // Moon follows Earth's orbit, then adds its own orbit around Earth.
    auto moonEarthOrbit = TransformationFactory::makeDynamicRotation(earthOrbitDegreesPerSecond, 0.0f, 1.0f, 0.0f);
    auto moonEarthTranslation = TransformationFactory::makeTranslation(earthOrbitRadius, 0.0f, 0.0f);
    auto moonOrbit = TransformationFactory::makeDynamicRotation(-80.0f, 0.0f, 1.0f, 0.0f);
    auto moonTranslation = TransformationFactory::makeTranslation(0.18f, 0.0f, 0.0f);
    auto moonScale = TransformationFactory::makeScale(0.035f);

    auto moonTransformation = std::make_unique<CompositeTransformation>();
    moonTransformation->add(std::move(moonEarthOrbit));
    moonTransformation->add(std::move(moonEarthTranslation));
    moonTransformation->add(std::move(moonOrbit));
    moonTransformation->add(std::move(moonTranslation));
    moonTransformation->add(std::move(moonScale));

    moonObject.setTransformation(std::move(moonTransformation));
    ShaderProgram::unuse();
    return scene;
}

std::unique_ptr<Scene> SceneFactory::createLightingTest()
{
    auto scene = std::make_unique<Scene>();
    scene->addLight();

    scene->configureCamera(179.0f, 270.0f, glm::vec3(0.0f, 10.0f, 0.175f), 45.0f);

    Shader vertex(GL_VERTEX_SHADER, "shaders/lighting/lighting.vert");
    Shader constantFragment(GL_FRAGMENT_SHADER, "shaders/unlit/constant.frag");
    Shader lambertFragment(GL_FRAGMENT_SHADER, "shaders/lighting/multi_light/lambert.frag");
    Shader phongFragment(GL_FRAGMENT_SHADER, "shaders/lighting/multi_light/phong.frag");
    Shader blinnFragment(GL_FRAGMENT_SHADER, "shaders/lighting/multi_light/blinn.frag");

    ShaderProgram& constantProgram = scene->addShaderProgram(vertex, constantFragment);
    ShaderProgram& lambertProgram = scene->addShaderProgram(vertex, lambertFragment, true, true);
    ShaderProgram& phongProgram = scene->addShaderProgram(vertex, phongFragment, true, true);
    ShaderProgram& blinnProgram = scene->addShaderProgram(vertex, blinnFragment, true, true);

    const glm::vec3 sphereColor(0.385f, 0.647f, 0.812f);

    Material& constantMaterial = scene->addMaterial();
    constantMaterial.setColor(sphereColor);

    Material& lambertMaterial = scene->addMaterial();
    lambertMaterial.setColor(sphereColor);
    lambertMaterial.setAmbientStrength(0.0f);

    Material& phongMaterial = scene->addMaterial();
    phongMaterial.setColor(sphereColor);
    phongMaterial.setAmbientStrength(0.08f);
    phongMaterial.setSpecularStrength(0.8f);
    phongMaterial.setShininess(32.0f);

    Material& blinnMaterial = scene->addMaterial();
    blinnMaterial.setColor(sphereColor);
    blinnMaterial.setAmbientStrength(0.08f);
    blinnMaterial.setSpecularStrength(0.8f);
    blinnMaterial.setShininess(128.0f);

    ShaderProgram::unuse();

	Model& sphereMesh = scene->addModel(sphere, std::size(sphere), VertexFormat::PositionNormal);

    const glm::vec3 positions[] = {
        { 2.0f, 0.0f, 0.0f},
        { 0.0f, 0.0f, -2.0f},
        { 0.0f, 0.0f,  2.0f},
        { -2.0f, 0.0f,  0.0f}
    };

    ShaderProgram* programs[] = {
        &constantProgram, &lambertProgram, &phongProgram, &blinnProgram
    };

    Material* sphereMaterials[] = {
        &constantMaterial, &lambertMaterial, &phongMaterial, &blinnMaterial
    };

    for (std::size_t i = 0; i < std::size(positions); i++)
    {
        DrawableObject& object = scene->addObject(sphereMesh, *programs[i], *sphereMaterials[i]);

        const glm::vec3& position = positions[i];

        auto transformation = std::make_unique<CompositeTransformation>();

        transformation->add(TransformationFactory::makeTranslation(position.x, position.y, position.z));
        transformation->add(TransformationFactory::makeScale(0.85f));

        object.setTransformation(std::move(transformation));
    }
    ShaderProgram::unuse();
    return scene;
}

std::unique_ptr<Scene> SceneFactory::createLitSolarSystem()
{
    auto scene = std::make_unique<Scene>();
    scene->addLight();  // White point light at the origin.

    scene->configureCamera(125.0f, 270.0f, glm::vec3(0.0f, 9.0f, 13.0f), 60.0f);

	Shader lightingVertex(GL_VERTEX_SHADER, "shaders/lighting/lighting.vert");
	Shader constantFragment(GL_FRAGMENT_SHADER, "shaders/unlit/constant.frag");
	Shader phongFragment(GL_FRAGMENT_SHADER, "shaders/lighting/multi_light/phong.frag");
	Shader blinnFragment(GL_FRAGMENT_SHADER, "shaders/lighting/multi_light/blinn.frag");

	ShaderProgram& constantProgram = scene->addShaderProgram(lightingVertex, constantFragment);
	ShaderProgram& phongProgram = scene->addShaderProgram(lightingVertex, phongFragment, true, true);
	ShaderProgram& blinnProgram = scene->addShaderProgram(lightingVertex, blinnFragment, true, true);

    Material& sunMaterial = scene->addMaterial();
    sunMaterial.setUseVertexColor(true);
    sunMaterial.setColor(glm::vec3(1.0f, 0.75f, 0.1f));

    Material& earthMaterial = scene->addMaterial();
    earthMaterial.setUseVertexColor(true);
    earthMaterial.setColor(glm::vec3(0.15f, 0.4f, 0.85f));
    earthMaterial.setShininess(32.0f);

    Material& moonMaterial = scene->addMaterial();
    moonMaterial.setUseVertexColor(true);
    moonMaterial.setColor(glm::vec3(0.65f, 0.65f, 0.68f));
    moonMaterial.setShininess(128.0f);
    moonMaterial.setSpecularStrength(0.25f);

    ShaderProgram::unuse();

    Model& sunMesh = scene->addModel(sun, std::size(sun), VertexFormat::PositionColorNormal);
    Model& earthMesh = scene->addModel(earth, std::size(earth), VertexFormat::PositionColorNormal);
    Model& moonMesh = scene->addModel(moon, std::size(moon), VertexFormat::PositionColorNormal);
	Model& rocketMesh = scene->addModel(rocket, std::size(rocket), VertexFormat::PositionColorNormal);

    DrawableObject& sunObject = scene->addObject(sunMesh, constantProgram, sunMaterial);
    DrawableObject& earthObject = scene->addObject(earthMesh, phongProgram, earthMaterial);
    DrawableObject& moonObject = scene->addObject(moonMesh, blinnProgram, moonMaterial);
	DrawableObject& rocketObject = scene->addObject(rocketMesh, blinnProgram, moonMaterial);

    auto sunTransformation = std::make_unique<CompositeTransformation>();

    sunTransformation->add(TransformationFactory::makeScale(1.2f));
	sunTransformation->add(TransformationFactory::makeDynamicRotation(30.0f, 0.0f, 1.0f, 0.0f));

	sunObject.setTransformation(std::move(sunTransformation));

    const float earthOrbitDegreesPerSecond = 20.0f;
    const float earthOrbitRadius = 4.5f;

    auto earthTransformation = std::make_unique<CompositeTransformation>();

    // Orbit around the Sun.
    earthTransformation->add(TransformationFactory::makeDynamicRotation(earthOrbitDegreesPerSecond, 0.0f, 1.0f, 0.0f));
    earthTransformation->add(TransformationFactory::makeTranslation(earthOrbitRadius, 0.0f, 0.0f));

    // Rotate around Earth's own axis.
    earthTransformation->add(TransformationFactory::makeDynamicRotation(70.0f, 0.0f, 1.0f, 0.0f));
    earthTransformation->add(TransformationFactory::makeScale(0.65f));

    earthObject.setTransformation(std::move(earthTransformation));

    auto moonTransformation = std::make_unique<CompositeTransformation>();

    // Follow Earth's orbital position.
    moonTransformation->add(TransformationFactory::makeDynamicRotation(earthOrbitDegreesPerSecond, 0.0f, 1.0f, 0.0f));
    moonTransformation->add(TransformationFactory::makeTranslation(earthOrbitRadius, 0.0f, 0.0f));

    // Orbit around Earth in its orbital frame.
    moonTransformation->add(TransformationFactory::makeDynamicRotation(80.0f, 0.0f, 1.0f, 0.0f));
    moonTransformation->add(TransformationFactory::makeTranslation(1.3f, 0.0f, 0.0f));
    moonTransformation->add(TransformationFactory::makeScale(0.25f));

    moonObject.setTransformation(std::move(moonTransformation));

	auto rocketTransformation = std::make_unique<CompositeTransformation>();

	rocketTransformation->add(TransformationFactory::makeDynamicRotation(earthOrbitDegreesPerSecond, 0.0f, 1.0f, 0.0f));
	rocketTransformation->add(TransformationFactory::makeTranslation(earthOrbitRadius, 0.0f, 0.0f));

    rocketTransformation->add(TransformationFactory::makeDynamicRotation(80.0f, 0.0f, 0.0f, 1.0f, 180.0f));
    rocketTransformation->add(TransformationFactory::makeTranslation(1.3f, 0.0f, 0.0f));
	rocketTransformation->add(TransformationFactory::makeScale(0.25f));

	rocketObject.setTransformation(std::move(rocketTransformation));
    ShaderProgram::unuse();
    return scene;
}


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

    // 80 trees with random positions, rotations and scales.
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

    // 24 bushes spread across the ground.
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
