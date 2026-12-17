#version 450 core

// out vec4 FragColor;

layout (location = 0) out vec4 FragColor; 
layout (location = 1) out vec4 BrightColor; 

in vec3 vPos;
in vec2 vTexCords;
in vec4 lightSpace_vPos;

in mat3 TBN;

uniform sampler2D albedo;
uniform sampler2D normal;
uniform sampler2D metallic;
uniform sampler2D roughness;
uniform sampler2D ao;

#include <pbrLighting.glsl>

// bool pl_skip(vec3 lightPos, vec3 pos, vec3 normal);

void main() {

    vec3 tex = texture(albedo, vTexCords).rgb;

    float metallicVal  = texture(metallic, vTexCords).r;
    float roughnessVal = texture(roughness, vTexCords).r;
    float aoVal        = texture(ao, vTexCords).r;

    vec3 color = aoVal * 0.05 * tex;

    vec3 N = texture(normal, vTexCords).xyz;
    N = (N * 2.0 - 1.0);
    N = normalize(TBN * N);

    // PBR Lighting
    vec3 V = normalize(camPos - vPos);
    vec3 R = reflect(-V, N);

    vec3 F0 = vec3(0.04);
    F0 = mix(F0, tex, metallicVal);

    for (uint i = 0; i < lightCount; i++) {

        // if (pl_skip(lights[i].position, vPos, TBN[2])) continue;

        vec3 Lo = pl_computePBR(lights[i], vPos, N, tex, F0, metallicVal, roughnessVal);
        color += Lo;
    }

    FragColor = vec4(color, 1.0f);
    // FragColor = vec4(N, 1.0f);
}