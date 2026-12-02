#include "DrawableObject.h"
#include "Model.h"
#include "ShaderProgram.h"
#include "transformations/ITransformation.h"
#include "Material.h"
#include "Texture.h"
#include "Light.h"

#include <utility>

DrawableObject::DrawableObject(Model& model, ShaderProgram& shaderProgram, Material& material, GLint id, bool selectable)
	: id(id), selectable(selectable), model(model), shaderProgram(shaderProgram), material(material)
{
}

void DrawableObject::setTransformation(std::unique_ptr<ITransformation> value)
{
	transformation = std::move(value);
	motionPaused = false;
	pausedAt = 0.0;
	pausedDuration = 0.0;
}
	
void DrawableObject::draw(double timeSeconds, bool writeId) const
{
	shaderProgram.setUniform("modelMatrix", modelMatrixAt(timeSeconds));

	if (writeId)
	{
		glStencilFunc(GL_ALWAYS, id, 0xFF);
	}

	material.apply(shaderProgram);
	model.draw();
}

bool DrawableObject::hasId(GLint clickedId) const
{
	return id == clickedId;
}

bool DrawableObject::isSelectable() const
{
	return selectable;
}

void DrawableObject::attachLight(Light& light)
{
	attachedLight = &light;
}

void DrawableObject::updateAttachedLight(double timeSeconds) const
{
	if (attachedLight) {
		const glm::mat4 pose = modelMatrixAt(timeSeconds);
		attachedLight->setPosition(glm::vec3(pose[3]));
	}
}

void DrawableObject::enablePauseOnClick()
{
	pauseOnClick = true;
}

void DrawableObject::onIdentifyClick(double timeSeconds)
{
	if (!pauseOnClick) {
		return;
	}

	if (motionPaused) {
		pausedDuration += timeSeconds - pausedAt;
		motionPaused = false;
	}
	else {
		pausedAt = timeSeconds;
		motionPaused = true;
	}
}

PlaceableModel DrawableObject::savePlaceableModel(double timeSeconds) const
{
	return { &model, &shaderProgram, &material, modelMatrixAt(timeSeconds) };
}

glm::mat4 DrawableObject::modelMatrixAt(double timeSeconds) const
{
	const double motionTime = (motionPaused ? pausedAt : timeSeconds) - pausedDuration;
	return transformation ? transformation->getMatrix(motionTime) : glm::mat4(1.0f);
}

DrawableObject::~DrawableObject() = default;
