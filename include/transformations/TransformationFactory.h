#pragma once

#include "StaticTransformation.h"
#include "DynamicTransformation.h"
#include "LinePathTransformation.h"
#include "BezierPathTransformation.h"

#include <memory>

class TransformationFactory final {
public:
    TransformationFactory() = delete;

    static std::unique_ptr<StaticTransformation> makeTranslation(float x, float y, float z);
    static std::unique_ptr<StaticTransformation> makeScale(float x, float y, float z);
    static std::unique_ptr<StaticTransformation> makeScale(float value);
    static std::unique_ptr<StaticTransformation> makeRotation(float angleDegrees, float x, float y, float z);
    static std::unique_ptr<StaticTransformation> makeStatic(const glm::mat4& matrix);
    static std::unique_ptr<DynamicTransformation> makeDynamicRotation(
        float degreesPerSecond, float x, float y, float z, float initialAngleDegrees = 0.0f
    );
    static std::unique_ptr<LinePathTransformation> makeLinePath(
        const glm::mat4& modelMatrix, const glm::vec3& from, const glm::vec3& to, double startTime
    );
    static std::unique_ptr<BezierPathTransformation> makeBezierPath(
        const std::vector<glm::vec3>& points, double secondsPerArc, bool alignToTangent = false
    );
};