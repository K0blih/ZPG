#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <sphere.h>

#include <glm/vec3.hpp>

#include <cstddef>
#include <iterator>
#include <memory>
#include <utility>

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
    lambertMaterial.setAmbientStrength(0.08f);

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
		transformation->add(TransformationFactory::makeRotation(90.0f, 0.0f, 1.0f, 0.0f));
        transformation->add(TransformationFactory::makeScale(0.85f));

        object.setTransformation(std::move(transformation));
    }
    ShaderProgram::unuse();
    return scene;
}
