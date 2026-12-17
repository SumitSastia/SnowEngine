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

#include <phongLighting.glsl>

void main() {

    vec3 tex   = texture(albedo, vTexCords).rgb;
    vec3 color = 0.1 * tex;

    vec3 N = texture(normal, vTexCords).xyz;
    N = (N * 2.0 - 1.0);
    N = normalize(TBN * N);

    for (uint i = 0; i < lightCount; i++) {

        vec3 lightColor = pl_computeSpecular(lights[i], vPos, tex, N);
        color += lightColor;
    }

    FragColor = vec4(color, 1.0f);
}