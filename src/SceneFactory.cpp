#include "SceneFactory.h"
#include "Scene.h"
#include "Shader.h"
#include "Texture.h"

#include <skybox.h>

#include <array>
#include <iterator>
#include <memory>

void SceneFactory::addSkybox(Scene& scene)
{
    Shader skyVertex(GL_VERTEX_SHADER, "shaders/skybox/skybox.vert");
    Shader skyFragment(GL_FRAGMENT_SHADER, "shaders/skybox/skybox.frag");
    ShaderProgram& skyProgram = scene.addShaderProgram(skyVertex, skyFragment, true, false);
    Model& skyModel = scene.addModel(skybox, std::size(skybox), VertexFormat::PositionNormalUv);

    const std::array<const char*, 6> faces = {
        "models/textures/cubemap/posx.jpg",
        "models/textures/cubemap/negx.jpg",
        "models/textures/cubemap/posy.jpg",
        "models/textures/cubemap/negy.jpg",
        "models/textures/cubemap/posz.jpg",
        "models/textures/cubemap/negz.jpg"
    };

    Material& skyMaterial = scene.addMaterial();
    skyMaterial.setTexture(std::make_shared<Texture>(faces));
    scene.setSkybox(skyModel, skyProgram, skyMaterial);
}
