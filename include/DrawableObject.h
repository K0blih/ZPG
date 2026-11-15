#pragma once

#include "PlaceableModel.h"

#include <glad/gl.h>
#include <glm/mat4x4.hpp>

#include <memory>

class Model;
class Material;
class ShaderProgram;
class ITransformation;

class DrawableObject {
public:
	DrawableObject(Model& model, ShaderProgram& shaderProgram, Material& material, GLint id, bool selectable = false);
	~DrawableObject();

	void setTransformation(std::unique_ptr<ITransformation> value);
	void draw(double timeSeconds, bool writeId = false) const;

	bool hasId(GLint clickedId) const;
	bool isSelectable() const;
	PlaceableModel savePlaceableModel(double timeSeconds) const;
	void stopLinePath(double timeSeconds);
	glm::mat4 modelMatrixAt(double timeSeconds) const;
private:
	GLint id;
	bool selectable;
	Model& model;
	ShaderProgram& shaderProgram;
	Material& material;

	std::unique_ptr<ITransformation> transformation;
};
