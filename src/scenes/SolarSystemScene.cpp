#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <earth.h>
#include <moon.h>
#include <sun.h>

#include <iterator>
#include <memory>
#include <utility>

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
