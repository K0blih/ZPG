#include "transformations/BezierPathTransformation.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x3.hpp>

#include <cmath>
#include <stdexcept>

BezierPathTransformation::BezierPathTransformation(const std::vector<glm::vec3>& points, double secondsPerArc, bool alignToTangent)
	: points(points), secondsPerArc(secondsPerArc), alignToTangent(alignToTangent)
{
	if (points.size() < 4 || (points.size() - 1) % 3 != 0) {
		throw std::invalid_argument("A Bezier path needs 4 points for the first arc and 3 for each additional arc");
	}
	if (secondsPerArc <= 0.0) {
		throw std::invalid_argument("Arc duration must be positive");
	}
}

int BezierPathTransformation::getArcCount() const
{
	return static_cast<int>((points.size() - 1) / 3);
}

glm::vec3 BezierPathTransformation::getPosition(int arc, float t) const
{
	const glm::mat4 A = {
		{-1.0f,  3.0f, -3.0f, 1.0f},
		{ 3.0f, -6.0f,  3.0f, 0.0f},
		{-3.0f,  3.0f,  0.0f, 0.0f},
		{ 1.0f,  0.0f,  0.0f, 0.0f}
	};

	const int first = 3 * arc;
	const glm::mat4x3 B(points[first], points[first + 1], points[first + 2], points[first + 3]);
	const glm::vec4 parameters(t * t * t, t * t, t, 1.0f);

	return parameters * A * glm::transpose(B);
}

glm::vec3 BezierPathTransformation::getTangent(int arc, float t) const
{
	const int first = 3 * arc;
	const glm::vec3& p0 = points[first];
	const glm::vec3& p1 = points[first + 1];
	const glm::vec3& p2 = points[first + 2];
	const glm::vec3& p3 = points[first + 3];

	const float u = 1.0f - t;

	return 3.0f * u * u * (p1 - p0) + 6.0f * u * t * (p2 - p1) + 3.0f * t * t * (p3 - p2);
}

glm::mat4 BezierPathTransformation::getMatrix(double timeSeconds) const
{
	const int arcCount = getArcCount();
	const double progress = std::fmod(timeSeconds / secondsPerArc, arcCount);
	const int arc = static_cast<int>(progress);
	const float t = static_cast<float>(progress - arc);

	glm::mat4 pose = glm::translate(glm::mat4(1.0f), getPosition(arc, t));
	if (!alignToTangent) {
		return pose;
	}

	const glm::vec3 tangent = getTangent(arc, t);
	if (glm::dot(tangent, tangent) < 0.00001f) {
		return pose;
	}

	const glm::vec3 forward = glm::normalize(tangent);
	glm::vec3 referenceUp(0.0f, 1.0f, 0.0f);
	if (std::abs(glm::dot(forward, referenceUp)) > 0.999f) {
		referenceUp = glm::vec3(0.0f, 0.0f, 1.0f);
	}

	const glm::vec3 right = glm::normalize(glm::cross(referenceUp, forward));
	const glm::vec3 up = glm::cross(forward, right);

	pose[0] = glm::vec4(right, 0.0f);
	pose[1] = glm::vec4(up, 0.0f);
	pose[2] = glm::vec4(forward, 0.0f);
	return pose;
}
