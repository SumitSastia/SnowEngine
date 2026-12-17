#version 450 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCords;

layout (std140, binding = 0) uniform CameraData {

    mat4 projection;
    mat4 view;
    vec3 camPos;
    float padding1;
};

out vec3 vPos;
out vec2 vTexCords;
out vec4 lightSpace_vPos;

out vec3 tangentFragPos;
out vec3 tangentViewPos;

out mat3 TBN;

uniform mat4 model;
uniform mat3 normalMatrix;
uniform mat4 lightSpaceMatrix;

void main(){

    gl_Position = projection * view * model * vec4(aPos, 0.0, 1.0);

    vPos      = vec3(model * vec4(aPos, 0.0, 1.0));
    vTexCords = aTexCords;

    // lightSpace_vPos = lightSpaceMatrix * vec4(vPos, 1.0);

    vec3 N = normalize(normalMatrix * vec3(0.0, 0.0, 1.0));
    vec3 T = normalize(mat3(model) * vec3(1.0, 0.0, 0.0));
    
    T = normalize(T - dot(T,N) * N);

    vec3 B = normalize(cross(N,T));
    
    TBN = mat3(T,B,N);

    mat3 worldToTangent = transpose(TBN);

    tangentFragPos = worldToTangent * vPos;
    tangentViewPos = worldToTangent * camPos;
}
