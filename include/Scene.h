#pragma once

#include "Model.h"
#include "ShaderProgram.h"
#include "DrawableObject.h"
#include "Camera.h"
#include "Light.h"
#include "Material.h"
#include "PlaceableModel.h"

#include <cstddef>
#include <memory>
#include <vector>

class Scene {
public:
	Scene() = default;
	~Scene();

	Scene(const Scene&) = delete;
	Scene& operator=(const Scene&) = delete;

	void configureCamera(float alphaDegrees, float fiDegrees, const glm::vec3& position, float fieldOfViewDegrees);
	void configureLight(const glm::vec3& position, const glm::vec3& color, float constant, float linear, float quadratic);
	Light& addLight(LightType type = LightType::Point);
	void addFlashlight();
	void toggleFlashlight();

	void rotateCamera(float deltaX, float deltaY);
	void resizeCamera(int width, int height);
	void moveCamera(float forwardInput, float rightInput, float deltaTime);

	Model& addModel(const float* vertices, std::size_t floatCount, VertexFormat format, GLenum drawingMode = GL_TRIANGLES);
	Material& addMaterial();
	ShaderProgram& addShaderProgram(const Shader& vertexShader, const Shader& fragmentShader, bool useCamera = true, bool useLighting = false);
	DrawableObject& addObject(Model& model, ShaderProgram& shaderProgram, Material& material, bool selectable = false);
	DrawableObject* findObject(GLint id);

	void setSkybox(Model& model, ShaderProgram& shaderProgram, Material& material);

	glm::vec3 unProject(const glm::vec3& pixel, const glm::vec4& viewport) const;
	void selectPlaceable(const DrawableObject& object, double timeSeconds);
	bool hasPlaceableModel() const;
	bool placeModel(const glm::vec3& position);

	void draw(double timeSeconds, bool writeIds = false);
	void clear();

private:
	Camera camera;
	int MaxLights = 10;
	std::vector<std::unique_ptr<Light>> lights;
	std::vector<ShaderProgram*> lightingPrograms;
	Light* flashlight = nullptr;
	std::unique_ptr<DrawableObject> skybox;

	std::vector<std::unique_ptr<Model>> models;
	std::vector<std::unique_ptr<Material>> materials;
	std::vector<std::unique_ptr<ShaderProgram>> shaderPrograms;
	std::vector<std::unique_ptr<DrawableObject>> objects;
	GLint nextId = 1;

	PlaceableModel selectedModel;
};
