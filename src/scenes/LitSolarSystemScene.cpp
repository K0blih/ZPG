#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <earth.h>
#include <moon.h>
#include <rocket.h>
#include <sun.h>

#include <glm/vec3.hpp>

#include <iterator>
#include <memory>
#include <utility>

std::unique_ptr<Scene> SceneFactory::createLitSolarSystem()
{
    auto scene = std::make_unique<Scene>();
    scene->addLight();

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
