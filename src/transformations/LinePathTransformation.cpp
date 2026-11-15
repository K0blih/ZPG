#include "transformations/LinePathTransformation.h"

#include <algorithm>

LinePathTransformation::LinePathTransformation(const glm::mat4& modelMatrix, const glm::vec3& from, const glm::vec3& to, double startTime)
	: modelMatrix(modelMatrix), from(from), to(to), startTime(startTime)
{
}

glm::mat4 LinePathTransformation::getMatrix(double timeSeconds) const
{
    const double travelDurationSeconds = 3.0;
    const double elapsedSeconds = timeSeconds - startTime;
    const float t = static_cast<float>(std::clamp(elapsedSeconds / travelDurationSeconds, 0.0, 1.0));

    const glm::vec3 position = from + t * (to - from);

    glm::mat4 result = modelMatrix;
    result[3] = glm::vec4(position, 1.0f);
    return result;
}
