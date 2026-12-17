#version 450 core

layout (location = 0) in vec2 aPos;

layout (std140, binding = 0) uniform CameraData {

    mat4 projection;
    mat4 view;
    vec3 camPos;
    float padding1;
};

uniform mat4 model;

void main(){

    gl_Position = projection * view * model * vec4(aPos, 0.0, 1.0);
}
