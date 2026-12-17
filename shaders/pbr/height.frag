#version 450 core

out vec4 FragColor;

in vec3 vPos;
in vec2 vTexCords;
in vec4 lightSpace_vPos;

in vec3 tangentFragPos;
in vec3 tangentViewPos;

in mat3 TBN;

uniform sampler2D albedo;
uniform sampler2D normal;
uniform sampler2D height;
uniform sampler2D metallic;
uniform sampler2D roughness;

uniform float height_scale;

#include <pbrLighting.glsl>

vec2 parallax_mapping1(vec3 view_dir) {

    const float numLayers = 10;

    float layerDepth = 1.0 / numLayers;
    float currentLayerDepth = 0.0;

    vec2 P = view_dir.xy * height_scale;
    // vec2 P = view_dir.xy / max(view_dir.z, 0.05) * height_scale;
    vec2 deltaTexCords = P / numLayers;

    vec2  currentTexCords   = vTexCords;
    float currentDepthValue = 1.0f - texture(height, vTexCords).r;

    while (currentLayerDepth < currentDepthValue) {

        currentTexCords   -= deltaTexCords;
        currentDepthValue  = 1.0f - texture(height, currentTexCords).r;
        currentLayerDepth += layerDepth;
    }

    // return currentTexCords;

    vec2 prevTexCords = currentTexCords + deltaTexCords;

    float afterDepth  = currentDepthValue - currentLayerDepth;
    float beforeDepth = texture(height, prevTexCords).r - currentLayerDepth + layerDepth;

    float weight = afterDepth / (afterDepth - beforeDepth);
    vec2 finalTexCords = prevTexCords * weight + currentTexCords * (1.0 - weight);

    return finalTexCords;
}

vec2 parallax_mapping(vec3 view_dir, vec2 dx, vec2 dy) {

    // More layers at grazing angles, fewer when looking straight on
    const float minLayers = 8.0;
    const float maxLayers = 32.0;

    float numLayers = mix(maxLayers, minLayers, abs(view_dir.z));

    float layerDepth = 1.0 / numLayers;
    float currentLayerDepth = 0.0;

    vec2 P = view_dir.xy * height_scale;
    // vec2 P = view_dir.xy / max(view_dir.z, 0.05) * height_scale;
    vec2 deltaTexCords = P / numLayers;

    vec2  currentTexCords   = vTexCords;
    // Use (1.0 - ...) here and below if 'height' is a real height map (white = high)
    float currentDepthValue = 1.0f - textureGrad(height, currentTexCords, dx, dy).r;

    while (currentLayerDepth < currentDepthValue) {
        currentTexCords   -= deltaTexCords;
        currentDepthValue  = 1.0f - textureGrad(height, currentTexCords, dx, dy).r;
        currentLayerDepth += layerDepth;
    }

    // Interpolate between the last two samples
    vec2 prevTexCords = currentTexCords + deltaTexCords;

    float afterDepth  = currentDepthValue - currentLayerDepth;
    float beforeDepth = 1.0f - textureGrad(height, prevTexCords, dx, dy).r - currentLayerDepth + layerDepth;

    float weight = afterDepth / (afterDepth - beforeDepth);
    return mix(currentTexCords, prevTexCords, weight);
}

void main() {

    // Parallax Mapping //
    vec2 dx = dFdx(vTexCords);
    vec2 dy = dFdy(vTexCords);

    vec3 view_dir   = normalize(tangentViewPos - tangentFragPos);
    // vec2 uv = parallax_mapping1(view_dir);
    vec2 uv = parallax_mapping(view_dir, dx, dy);

    if (uv.x > 1.0 || uv.y > 1.0 || uv.x < 0.0 || uv.y < 0.0)
        discard;

    // Usual Calculations //
    vec3 tex = texture(albedo, uv).rgb;
    vec3 N   = texture(normal, uv).xyz;

    float metallicVal  = texture(metallic, uv).r;
    float roughnessVal = texture(roughness, uv).r;

    vec3 color = 0.01 * tex; // Ambient
        
    N = (N * 2.0 - 1.0);
    N = normalize(TBN * N);

    // PBR Lighting
    vec3 V = normalize(camPos - vPos);
    vec3 R = reflect(-V, N);

    vec3 F0 = vec3(0.04);
    F0 = mix(F0, tex, metallicVal);

    for (uint i = 0; i < lightCount; i++) {

        vec3 Lo = pl_computePBR(lights[i], vPos, N, tex, F0, metallicVal, roughnessVal);
        color += Lo;
    }

    FragColor = vec4(color, 1.0);
    // FragColor = vec4(normal * 0.5 + 0.5, 1.0);
}