#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "transformations/BezierPathTransformation.h"
#include "transformations/CompositeTransformation.h"
#include "transformations/TransformationFactory.h"

#include <rocket.h>
#include <sphere.h>

#include <glm/vec3.hpp>

#include <cstddef>
#include <iterator>
#include <memory>
#include <utility>
#include <vector>

Model& SceneFactory::addBezierTrackMesh(Scene& scene, const BezierPathTransformation& path)
{
    int stepsPerArc = 32;
    std::vector<float> vertices;

    for (int arc = 0; arc < path.getArcCount(); arc++)
    {
        for (int step = 0; step < stepsPerArc; step++)
        {
            const float t = static_cast<float>(step) / stepsPerArc;
            const glm::vec3 point = path.getPosition(arc, t);

            vertices.insert(vertices.end(), {point.x, point.y, point.z, 1.0f, 1.0f, 1.0f});
        }
    }

    return scene.addModel(vertices.data(), vertices.size(), VertexFormat::PositionColor, GL_LINE_LOOP);
}

std::unique_ptr<Scene> SceneFactory::createBezierTrack()
{
    auto scene = std::make_unique<Scene>();
    scene->configureCamera(135.0f, 270.0f, glm::vec3(0.0f, 8.0f, 8.0f), 55.0f);

    Shader vertex(GL_VERTEX_SHADER, "shaders/unlit/transform3D.vert");
    Shader fragment(GL_FRAGMENT_SHADER, "shaders/unlit/constant.frag");
    ShaderProgram& program = scene->addShaderProgram(vertex, fragment);
    Material& markerMaterial = scene->addMaterial();
    markerMaterial.setColor(glm::vec3(0.25f, 0.85f, 1.0f));

    Material& rocketMaterial = scene->addMaterial();
    rocketMaterial.setUseVertexColor(true);

    const std::vector<glm::vec3> points = {
        {-4, 0,  0}, {-4, 0, -2}, {-2, 0, -3}, { 0, 0, -3},
                     { 1, 0, -3}, { 4, 0, -2}, { 4, 0,  0},
                     { 3, 0,  1}, { 2, 0,  3}, { 0, 0,  3},
                     {-2, 0,  3}, {-4, 0,  2}, {-4, 0,  0}
    };

    auto path = TransformationFactory::makeBezierPath(points, 3.0, true);

    Model& trackMesh = addBezierTrackMesh(*scene, *path);
    scene->addObject(trackMesh, program, markerMaterial);

    Model& markerMesh = scene->addModel(sphere, std::size(sphere), VertexFormat::PositionNormal);

    for (std::size_t i = 0; i + 1 < points.size(); i++)
    {
        const glm::vec3& point = points[i];
        DrawableObject& marker = scene->addObject(markerMesh, program, markerMaterial);

        auto transform = std::make_unique<CompositeTransformation>();
        transform->add(TransformationFactory::makeTranslation(point.x, point.y, point.z));
        transform->add(TransformationFactory::makeScale(0.12f));
        marker.setTransformation(std::move(transform));
    }

    Model& rocketMesh = scene->addModel(rocket, std::size(rocket), VertexFormat::PositionColorNormal);
    DrawableObject& rocketObject = scene->addObject(rocketMesh, program, rocketMaterial);
	rocketObject.enablePauseOnClick();

    auto motion = std::make_unique<CompositeTransformation>();
    motion->add(std::move(path));
    motion->add(TransformationFactory::makeRotation(90.0f, 1.0f, 0.0f, 0.0f));
    motion->add(TransformationFactory::makeScale(0.45f));
    rocketObject.setTransformation(std::move(motion));

    ShaderProgram::unuse();
    return scene;
}
