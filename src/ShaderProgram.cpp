#include "ShaderProgram.h"
#include "Shader.h"
#include "Light.h"
#include "Material.h"

#include <GLFW/glfw3.h>

#include <stdexcept>
#include <string>
#include <ctime>

void ShaderProgram::link(const Shader& vertex, const Shader& fragment)
{
	reset();

	shaderProgramId = glCreateProgram();
	if (shaderProgramId == 0)
	{
		throw std::runtime_error("Unable to create shader program");
	}

	vertex.attachTo(shaderProgramId);
	fragment.attachTo(shaderProgramId);

	glLinkProgram(shaderProgramId);

	GLint success = GL_FALSE;
	glGetProgramiv(shaderProgramId, GL_LINK_STATUS, &success);

	if (!success)
	{
		char infoLog[1024];
		glGetProgramInfoLog(shaderProgramId, sizeof(infoLog), nullptr, infoLog);

		reset();
		throw std::runtime_error("Shader program linking failed:\n" + std::string(infoLog));
	}

	vertex.detachFrom(shaderProgramId);
	fragment.detachFrom(shaderProgramId);
}

void ShaderProgram::use() const
{
	glUseProgram(shaderProgramId);
}

void ShaderProgram::unuse()
{
	glUseProgram(0);
}

void ShaderProgram::updateTimeUniform() const
{
	GLint timeLocation = findUniformLocation("time");
	if (timeLocation != -1)
	{
		const std::time_t now = std::time(nullptr);
		std::tm local{};

		if (localtime_s(&local, &now) == 0)
		{
			const float seconds = static_cast<float>((local.tm_hour % 12) * 3600 + local.tm_min * 60 + local.tm_sec);

			setUniform("time", seconds);
		}
	}
}

void ShaderProgram::reset()
{
	if (shaderProgramId != 0)
	{
		glDeleteProgram(shaderProgramId);
		shaderProgramId = 0;
	}
}

GLint ShaderProgram::findUniformLocation(const char* name) const
{
	if (shaderProgramId == 0)
	{
		throw std::runtime_error("Shader program is not linked");
	}

	return glGetUniformLocation(shaderProgramId, name);
}

GLint ShaderProgram::getUniformLocation(const char* name) const
{
	const GLint location = findUniformLocation(name);

	if (location == -1)
	{
		throw std::runtime_error(std::string("Uniform is missing or inactive: ") + name);
	}

	return location;
}

void ShaderProgram::setUniform(const char* name, int value) const
{
	GLint location = getUniformLocation(name);
	use();
	glUniform1i(location, value);
}

void ShaderProgram::setUniform(const char* name, float value) const
{
	GLint location = getUniformLocation(name);
	use();
	glUniform1f(location, value);
}

void ShaderProgram::setUniform(const char* name, const glm::vec3& value) const
{
	GLint location = getUniformLocation(name);
	use();
	glUniform3f(location, value.x, value.y, value.z);
}

void ShaderProgram::setUniform(const char* name, const glm::mat4& value) const
{
	GLint location = getUniformLocation(name);
	use();
	glUniformMatrix4fv(location, 1, GL_FALSE, &value[0][0]);
}

void ShaderProgram::setOptionalUniform(const char* name, float value) const
{
	const GLint location = findUniformLocation(name);

	if (location == -1) {
		return;
	}

	use();
	glUniform1f(location, value);
}

void ShaderProgram::setOptionalUniform(const char* name, const glm::vec3& value) const
{
	const GLint location = findUniformLocation(name);

	if (location == -1) {
		return;
	}

	use();
	glUniform3f(location, value.x, value.y, value.z);
}

void ShaderProgram::onCameraChanged(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix, const glm::vec3& position)
{
	cameraView = viewMatrix;
	cameraProjection = projectionMatrix;
	cameraPosition = position;

	setUniform("viewMatrix", cameraView);
	setUniform("projectionMatrix", cameraProjection);

	GLint cameraPosLocation = findUniformLocation("cameraPosition");
	if (cameraPosLocation != -1)
	{
		setUniform("cameraPosition", cameraPosition);
	}
}

void ShaderProgram::onLightChanged(int index, const LightData& light)
{
	const std::string prefix = "lights[" + std::to_string(index) + "].";

	setUniform((prefix + "type").c_str(), static_cast<int>(light.type));
	setUniform((prefix + "position").c_str(), light.position);
	setUniform((prefix + "direction").c_str(), light.direction);
	setUniform((prefix + "attenuation").c_str(), light.attenuation);
	setUniform((prefix + "color").c_str(), light.enabled ? light.color : glm::vec3(0.0f));
}

ShaderProgram::~ShaderProgram()
{
	reset();
}
