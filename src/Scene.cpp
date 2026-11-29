#include "Scene.h"
#include "Shader.h"
#include "transformations/TransformationFactory.h"

#include <memory>
#include <utility>
#include <stdexcept>

void Scene::configureCamera(float alphaDegrees, float fiDegrees, const glm::vec3& position, float fieldOfViewDegrees)
{
	camera.setPosition(position);
	camera.setAngles(alphaDegrees, fiDegrees);
	camera.setFieldOfView(fieldOfViewDegrees);
}

void Scene::configureLight(const glm::vec3& position, const glm::vec3& color, float constant, float linear, float quadratic)
{
    Light& light = lights.empty() ? addLight() : *lights.front();
	light.setPosition(position);
	light.setColor(color);
	light.setAttenuation(constant, linear, quadratic);
}

Light& Scene::addLight(LightType type)
{
    const int index = static_cast<int>(lights.size());
    if (index >= MaxLights) {
        throw std::runtime_error("Scene exceeds MaxLights");
    }

    lights.push_back(std::make_unique<Light>(index, type));
    Light& light = *lights.back();
    for (ShaderProgram* program : lightingPrograms) {
        light.subscribe(*program);
        program->setUniform("numberOfLights", static_cast<int>(lights.size()));
    }
    return light;
}

void Scene::addFlashlight()
{
    if (flashlight) {
        return;
    }

    flashlight = &addLight(LightType::Spot);
    flashlight->toggle();
}

void Scene::toggleFlashlight()
{
    if (flashlight) {
        flashlight->toggle();
    }
}

void Scene::rotateCamera(float deltaX, float deltaY)
{
    camera.rotate(deltaX, deltaY);
}

void Scene::resizeCamera(int width, int height)
{
	camera.resize(width, height);
}

void Scene::moveCamera(float forwardInput, float rightInput, float deltaTime)
{
	camera.move(forwardInput, rightInput, deltaTime);
}

Model& Scene::addModel(const float* vertices, std::size_t floatCount, VertexFormat format, GLenum drawingMode)
{
    auto model = std::make_unique<Model>();
    model->create(vertices, floatCount, format, drawingMode);

    models.push_back(std::move(model));
    return *models.back();
}

Material& Scene::addMaterial()
{
    materials.push_back(std::make_unique<Material>());

    return *materials.back();
}

ShaderProgram& Scene::addShaderProgram(const Shader& vertexShader, const Shader& fragmentShader, bool useCamera, bool useLighting)
{
    auto program = std::make_unique<ShaderProgram>();
    program->link(vertexShader, fragmentShader);

    shaderPrograms.push_back(std::move(program));

    ShaderProgram& result = *shaderPrograms.back();

	if (useCamera)
	{
        camera.subscribe(result);
	}

    if (useLighting) {
        lightingPrograms.push_back(&result);
        for (const auto& light : lights) {
            light->subscribe(result);
        }
        result.setUniform("numberOfLights", static_cast<int>(lights.size()));
    }

    return result;
}

DrawableObject& Scene::addObject(Model& model, ShaderProgram& shaderProgram, Material& material, bool selectable)
{
    if (nextId > 255)
    {
        throw std::runtime_error("Scene has used all 255 stencil IDs");
    }

    objects.push_back(std::make_unique<DrawableObject>(model, shaderProgram, material, nextId, selectable));

	nextId++;
    return *objects.back();
}

DrawableObject* Scene::findObject(GLint id)
{
    for (const auto& object : objects)
    {
        if (object->hasId(id))
        {
			return object.get();    
        }
    }

    return nullptr;
}

void Scene::setSkybox(Model& model, ShaderProgram& shaderProgram, Material& material)
{
    skybox = std::make_unique<DrawableObject>(model, shaderProgram, material, 0);
}

glm::vec3 Scene::unProject(const glm::vec3& pixel, const glm::vec4& viewport) const
{
	return camera.unProject(pixel, viewport);
}

void Scene::selectPlaceable(const DrawableObject& object, double timeSeconds)
{
    selectedModel = object.savePlaceableModel(timeSeconds);
}

bool Scene::hasPlaceableModel() const
{
    return selectedModel.mesh != nullptr;
}

bool Scene::placeModel(const glm::vec3& position)
{
    if (!hasPlaceableModel() || nextId > 255)
    {
        return false;
    }
    glm::mat4 pose = selectedModel.pose;
    pose[3] = glm::vec4(position, 1.0f);
    auto transform = TransformationFactory::makeStatic(pose);
    DrawableObject& object = addObject(*selectedModel.mesh, *selectedModel.program, *selectedModel.material, true);
    object.setTransformation(std::move(transform));
    return true;
}

void Scene::draw(double timeSeconds, bool writeIds)
{
    for (const auto& program : shaderPrograms)
    {
        program->updateTimeUniform();
    }

    if (writeIds)
    {
        glEnable(GL_STENCIL_TEST);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    }

    if (flashlight) {
        camera.aimFlashlight(*flashlight);
    }

    for (const auto& object : objects)
    {
        object->updateAttachedLight(timeSeconds);
    }

    for (const auto& object : objects)
    {
        object->draw(timeSeconds, writeIds);
    }

	if (writeIds)
	{
		glDisable(GL_STENCIL_TEST);
	}

    if (skybox)
    {
        glDepthFunc(GL_LEQUAL);
        glDepthMask(GL_FALSE);
        skybox->draw(timeSeconds);
        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);
    }
}

void Scene::clear()
{
    for (const auto& program : shaderPrograms) {
        camera.unsubscribe(*program);
    }
    for (ShaderProgram* program : lightingPrograms) {
        for (const auto& light : lights) {
            light->unsubscribe(*program);
        }
    }
    flashlight = nullptr;
    lightingPrograms.clear();
    lights.clear();
    selectedModel = {};
    skybox.reset();
    objects.clear();
    nextId = 1;
	materials.clear();
    models.clear();
    shaderPrograms.clear();
}

Scene::~Scene()
{
	clear();
}
