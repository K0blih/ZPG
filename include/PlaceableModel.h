#pragma once

#include <glm/mat4x4.hpp>

class Model;
class ShaderProgram;
class Material;

struct PlaceableModel {
	Model* mesh = nullptr;
	ShaderProgram* program = nullptr;
	Material* material = nullptr;
	glm::mat4 pose{ 1.0f };
};
