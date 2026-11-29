#include "transformations/BezierPathTransformation.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x3.hpp>

#include <cmath>
#include <stdexcept>

BezierPathTransformation::BezierPathTransformation(const std::vector<glm::vec3>& points, double secondsPerArc)
	: points(points), secondsPerArc(secondsPerArc) {
	if (points.size() < 4 || (points.size() - 1) % 3 != 0) {
		throw std::invalid_argument("A Bezier path needs 4 points for the first arc and 3 for each additional arc");
	}
	if (secondsPerArc <= 0.0) {
		throw std::invalid_argument("Arc duration must be positive");
	}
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

glm::mat4 BezierPathTransformation::getMatrix(double timeSeconds) const
{
	const int arcCount = static_cast<int>((points.size() - 1) / 3);
	const double progress = std::fmod(timeSeconds / secondsPerArc, arcCount);
	const int arc = static_cast<int>(progress);
	const float t = static_cast<float>(progress - arc);

	return glm::translate(glm::mat4(1.0f), getPosition(arc, t));
}
