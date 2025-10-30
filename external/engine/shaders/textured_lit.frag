#version 450

layout (location = 0) in vec3 inColor;
layout (location = 1) in vec2 inTexCoord;

layout (location = 0) out vec4 outFragColor;

layout (set = 0, binding = 1) uniform SceneData
{
    vec4 FogColor;
    vec4 FogDistance;
    vec4 AmbientColor;
    vec4 SunDirection;
    vec4 SunColor;
} sceneData;

layout (set = 2, binding = 0) uniform sampler2D texSampler;

void main()
{
    vec4 texColor = texture(texSampler, inTexCoord);
    outFragColor = texColor * vec4(inColor, 1.0f);
}
