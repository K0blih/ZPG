#pragma once

#include "ITransformation.h"

#include <glm/vec3.hpp>

class LinePathTransformation final : public ITransformation {
public:
    LinePathTransformation(const glm::mat4& modelMatrix, const glm::vec3& from, const glm::vec3& to, double startTime);

    glm::mat4 getMatrix(double timeSeconds) const override;

private:
    glm::mat4 modelMatrix;
    glm::vec3 from;
    glm::vec3 to;
    double startTime;
};