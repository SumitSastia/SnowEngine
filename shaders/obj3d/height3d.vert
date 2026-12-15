#version 450 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aTangent;
layout (location = 3) in vec2 aTexCords;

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

    gl_Position = projection * view * model * vec4(aPos, 1.0);

    vPos      = vec3(model * vec4(aPos, 1.0));
    vTexCords = aTexCords;

    lightSpace_vPos = lightSpaceMatrix * vec4(vPos, 1.0);

    vec3 N = normalize(normalMatrix * aNormal);
    vec3 T = normalize(mat3(model) * aTangent);
    
    T = normalize(T - dot(T,N) * N);

    vec3 B = normalize(cross(N,T));
    
    TBN = mat3(T,B,N);

    mat3 worldToTangent = transpose(TBN);

    tangentFragPos = worldToTangent * vPos;
    tangentViewPos = worldToTangent * camPos;
}
