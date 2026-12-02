#pragma once

#include "ITransformation.h"

#include <glm/vec3.hpp>
#include <vector>

class BezierPathTransformation final : public ITransformation {
public:
    BezierPathTransformation(const std::vector<glm::vec3>& points, double secondsPerArc, bool alignToTangent = false);

    int getArcCount() const;
    glm::vec3 getPosition(int arc, float t) const;
    glm::mat4 getMatrix(double timeSeconds) const override;

private:
    glm::vec3 getTangent(int arc, float t) const;

    std::vector<glm::vec3> points;
    double secondsPerArc;
    bool alignToTangent;
};