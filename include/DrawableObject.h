#pragma once

#include "PlaceableModel.h"

#include <glad/gl.h>
#include <glm/mat4x4.hpp>

#include <memory>

class Model;
class Material;
class ShaderProgram;
class ITransformation;
class Light;

class DrawableObject {
public:
	DrawableObject(Model& model, ShaderProgram& shaderProgram, Material& material, GLint id, bool selectable = false);
	~DrawableObject();

	void setTransformation(std::unique_ptr<ITransformation> value);
	void draw(double timeSeconds, bool writeId = false) const;

	glm::mat4 modelMatrixAt(double timeSeconds) const;

	bool hasId(GLint clickedId) const;
	bool isSelectable() const;
	PlaceableModel savePlaceableModel(double timeSeconds) const;

	void attachLight(Light& light);
	void updateAttachedLight(double timeSeconds) const;
	void enablePauseOnClick();
	void onIdentifyClick(double timeSeconds);
private:
	GLint id;
	bool selectable;
	Model& model;
	ShaderProgram& shaderProgram;
	Material& material;

	Light* attachedLight = nullptr;
	bool pauseOnClick = false;
	bool motionPaused = false;
	double pausedAt = 0.0;
	double pausedDuration = 0.0;

	std::unique_ptr<ITransformation> transformation;
};
