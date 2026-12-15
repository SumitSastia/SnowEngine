#version 450 core

// out vec4 FragColor;

layout (location = 0) out vec4 FragColor; 
layout (location = 1) out vec4 BrightColor; 

in vec3 vPos;
in vec3 vNormal;
in vec2 vTexCords;
in vec4 lightSpace_vPos;

uniform sampler2D albedo;
uniform sampler2D metallic;
uniform sampler2D roughness;

#include <pbrLighting.glsl>

void main() {

    vec3 tex   = texture(albedo, vTexCords).rgb;
    vec3 color = 0.05 * tex;

    float metallicVal  = texture(metallic, vTexCords).r;
    float roughnessVal = texture(roughness, vTexCords).r;

    // PBR Lighting
    vec3 N = vNormal;
    vec3 V = normalize(camPos - vPos);
    vec3 R = reflect(-V, N);

    vec3 F0 = vec3(0.04);
    F0 = mix(F0, tex, metallicVal);

    for (uint i = 0; i < lightCount; i++) {

        vec3 Lo = pl_computePBR(lights[i], vPos, N, tex, F0, metallicVal, roughnessVal);
        color += Lo;
    }

    FragColor = vec4(color, 1.0f);
}