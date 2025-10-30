#version 450

layout (location = 0) in vec3 inColor;
layout (location = 0) out vec4 outFragColor;

layout (set = 0, binding = 1) uniform SceneData
{
    vec4 FogColor;
    vec4 FogDistance;
    vec4 AmbientColor;
    vec4 SunDirection;
    vec4 SunColor;
} sceneData;

void main()
{
    outFragColor = vec4(inColor + sceneData.AmbientColor.xyz, 1.0);
}
