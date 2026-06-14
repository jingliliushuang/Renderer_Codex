#include "Renderer.hpp"

namespace renderer {

namespace {

const char* vertexSourceCore = R"(#version 330 core
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;

out vec3 vWorldNormal;
out vec3 vVertexColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

void main()
{
    vec4 worldPosition = uModel * vec4(aPosition, 1.0);
    gl_Position = uProjection * uView * worldPosition;
    vWorldNormal = mat3(uModel) * aNormal;
    vVertexColor = aColor;
}
)";

const char* fragmentSourceCore = R"(#version 330 core
in vec3 vWorldNormal;
in vec3 vVertexColor;
out vec4 fragColor;

uniform vec3 uMaterialTint;
uniform vec3 uLightDirection;
uniform vec3 uLightColor;
uniform float uLightIntensity;
uniform vec3 uAmbientColor;
uniform float uAmbientIntensity;

void main()
{
    vec3 normal = normalize(vWorldNormal);
    vec3 lightDir = normalize(-uLightDirection);
    float diffuseAmount = max(dot(normal, lightDir), 0.0);
    vec3 baseColor = vVertexColor * uMaterialTint;
    vec3 ambient = uAmbientColor * uAmbientIntensity;
    vec3 diffuse = uLightColor * diffuseAmount * uLightIntensity;
    fragColor = vec4(baseColor * (ambient + diffuse), 1.0);
}
)";

const char* vertexSourceCompat = R"(#version 120
attribute vec3 aPosition;
attribute vec3 aNormal;
attribute vec3 aColor;

varying vec3 vWorldNormal;
varying vec3 vVertexColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

void main()
{
    vec4 worldPosition = uModel * vec4(aPosition, 1.0);
    gl_Position = uProjection * uView * worldPosition;
    vWorldNormal = mat3(uModel) * aNormal;
    vVertexColor = aColor;
}
)";

const char* fragmentSourceCompat = R"(#version 120
varying vec3 vWorldNormal;
varying vec3 vVertexColor;

uniform vec3 uMaterialTint;
uniform vec3 uLightDirection;
uniform vec3 uLightColor;
uniform float uLightIntensity;
uniform vec3 uAmbientColor;
uniform float uAmbientIntensity;

void main()
{
    vec3 normal = normalize(vWorldNormal);
    vec3 lightDir = normalize(-uLightDirection);
    float diffuseAmount = max(dot(normal, lightDir), 0.0);
    vec3 baseColor = vVertexColor * uMaterialTint;
    vec3 ambient = uAmbientColor * uAmbientIntensity;
    vec3 diffuse = uLightColor * diffuseAmount * uLightIntensity;
    gl_FragColor = vec4(baseColor * (ambient + diffuse), 1.0);
}
)";

} // namespace

Renderer::Renderer(bool coreProfile)
    : shader_(coreProfile ? vertexSourceCore : vertexSourceCompat, coreProfile ? fragmentSourceCore : fragmentSourceCompat)
{
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
}

void Renderer::draw(int width, int height, const Scene& scene)
{
    glViewport(0, 0, width, height);
    glClearColor(0.04f, 0.055f, 0.075f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPolygonMode(GL_FRONT_AND_BACK, scene.wireframe() ? GL_LINE : GL_FILL);

    const Mat4 view = scene.camera().viewMatrix();
    const Mat4 projection =
        Mat4::perspective(60.0f * Pi / 180.0f, static_cast<float>(width) / static_cast<float>(height), 0.1f, 100.0f);

    shader_.use();
    shader_.setMat4("uView", view);
    shader_.setMat4("uProjection", projection);
    shader_.setVec3("uLightDirection", scene.sun().direction);
    shader_.setVec3("uLightColor", scene.sun().color);
    shader_.setFloat("uLightIntensity", scene.sun().intensity);
    shader_.setVec3("uAmbientColor", scene.ambient().color);
    shader_.setFloat("uAmbientIntensity", scene.ambient().intensity);

    for (const Model& model : scene.models()) {
        shader_.setMat4("uModel", model.transform());
        shader_.setVec3("uMaterialTint", model.material().tint);
        model.mesh().draw();
    }
}

} // namespace renderer
