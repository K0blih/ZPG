#pragma once

#include "VertexFormat.h"

#include <glad/gl.h>
#include <cstddef>
#include <glm/mat4x4.hpp>
#include <vector>

class Model {
public:
	Model() = default;
	~Model();

	Model(const Model&) = delete;
	Model& operator=(const Model&) = delete;

	void create(const float* vertices, std::size_t floatCount, VertexFormat format, GLenum drawingMode = GL_TRIANGLES);
	void setInstanceMatrices(const std::vector<glm::mat4>& matrices);

	void draw() const;
	void reset();

private:
	GLuint VBO = 0;
	GLuint VAO = 0;
	GLuint instanceVBO = 0;
	GLsizei instanceCount = 0;
	GLsizei vertexCount = 0;
	GLenum drawingMode = GL_TRIANGLES;
};