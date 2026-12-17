#version 450 core

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

uniform vec3 color;

void main(){

    const float gamma = 2.3;

    vec3 finalColor = pow(color, vec3(1.0 / gamma));   // Gamma Correction

    FragColor   = vec4(finalColor, 1.0f);
    BrightColor = FragColor;
}