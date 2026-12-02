#include "transformations/TransformationFactory.h"

std::unique_ptr<StaticTransformation>TransformationFactory::makeTranslation(float x, float y, float z)
{
    auto transformation = std::make_unique<StaticTransformation>();
    transformation->translate(x, y, z);
    return transformation;
}

std::unique_ptr<StaticTransformation>TransformationFactory::makeScale(float x, float y, float z)
{
    auto transformation = std::make_unique<StaticTransformation>();
    transformation->scale(x, y, z);
    return transformation;
}

std::unique_ptr<StaticTransformation>TransformationFactory::makeScale(float value)
{
    return makeScale(value, value, value);
}

std::unique_ptr<StaticTransformation>TransformationFactory::makeRotation(float angleDegrees, float x, float y, float z)
{
    auto transformation = std::make_unique<StaticTransformation>();
    transformation->rotate(angleDegrees, x, y, z);
    return transformation;
}

std::unique_ptr<StaticTransformation> TransformationFactory::makeStatic(const glm::mat4& matrix)
{
    return std::make_unique<StaticTransformation>(matrix);
}

std::unique_ptr<DynamicTransformation>TransformationFactory::makeDynamicRotation(
    float degreesPerSecond, float x, float y, float z, float initialAngleDegrees
)
{
    return std::make_unique<DynamicTransformation>(degreesPerSecond, x, y, z, initialAngleDegrees);
}

std::unique_ptr<LinePathTransformation> TransformationFactory::makeLinePath(
    const glm::mat4& modelMatrix, const glm::vec3& from, const glm::vec3& to, double startTime
)
{
    return std::make_unique<LinePathTransformation>(modelMatrix, from, to, startTime);
}

std::unique_ptr<BezierPathTransformation> TransformationFactory::makeBezierPath(
    const std::vector<glm::vec3>& points, double secondsPerArc, bool alignToTangent
)
{
    return std::make_unique<BezierPathTransformation>(points, secondsPerArc, alignToTangent);
}
