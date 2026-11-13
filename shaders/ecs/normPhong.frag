#version 450 core

// out vec4 FragColor;

layout (location = 0) out vec4 FragColor; 
layout (location = 1) out vec4 BrightColor; 

in vec3 vPos;
in vec2 vTexCords;
in vec4 lightSpace_vPos;

in mat3 TBN;

uniform sampler2D albedo;
uniform sampler2D normalMap;

#include <ecs_lighting.glsl>

void main() {

    vec3 tex     = texture(albedo, vTexCords).rgb;
    vec3 vNormal = texture(normalMap, vTexCords).xyz;

    vec3 color = 0.01 * tex; // Ambient

    vNormal = (vNormal * 2.0 - 1.0);
    vNormal = normalize(TBN * vNormal);

    // Point Shadow
    for (int i = 0; i < light_count; i++) {

        vec3 lightColor = vec3(0.0);

        lightColor += calcPointLight(pl[i], tex, vNormal);
        // lightColor += calcPointLightDiffuse(pl[i], tex, vNormal);
        // lightColor *= (1.0 - calcShadow(pl[i], depthMap[i]));

        color += lightColor;
        // color += vec3(1.0, 0.0, 0.0);
    }

    if (useSpotLight) {
        color += calcSpotLight(tex, vNormal);
    }

    FragColor = vec4(color, 1.0);

    float brightness = dot(FragColor.rgb, vec3(0.2126, 0.7152, 0.0722));

    if (brightness > 1.0) 
        BrightColor = FragColor;
    else 
        BrightColor = vec4(0.0, 0.0, 0.0, 1.0);

    // FragColor = vec4(vNormal * 0.5 + 0.5, 1.0);
}