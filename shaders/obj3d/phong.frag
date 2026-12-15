#version 450 core

// out vec4 FragColor;

layout (location = 0) out vec4 FragColor; 
layout (location = 1) out vec4 BrightColor; 

in vec3 vPos;
in vec3 vNormal;
in vec2 vTexCords;
in vec4 lightSpace_vPos;

uniform sampler2D albedo;

#include <phongLighting.glsl>

void main() {

    vec3 tex   = texture(albedo, vTexCords).rgb;
    vec3 color = 0.1 * tex; // Ambient
    
    vec3 normal = normalize(vNormal);

    for (uint i = 0; i < lightCount; i++) {

        vec3 lightColor = pl_computeSpecular(lights[i], vPos, tex, normal);
        color += lightColor;
    }

    FragColor = vec4(color, 1.0f);
}