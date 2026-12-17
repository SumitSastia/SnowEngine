#define MAX_LIGHTS 16

struct PointLightUBO {

    vec3  position;
    float constant;

    vec3  color;
    float linear;

    vec3  padding0;
    float quadratic;
};

// ----------------------------------------------- //

layout (std140, binding = 0) uniform CameraData {

    mat4  projection;
    mat4  view;
    vec3  camPos;
    float padding1;
};

layout (std140, binding = 1) uniform PointLightData {

    PointLightUBO lights[MAX_LIGHTS];

    vec3 padding0;
    uint lightCount;
};

// ----------------------------------------------- //

uniform float far_plane;
uniform samplerCube shadowDepthMaps[MAX_LIGHTS];

// ----------------------------------------------- //

vec3 pl_computeDiffuse(PointLightUBO plight, vec3 pos, vec3 tex, vec3 normal) {

    vec3 lightDir = normalize(plight.position - pos);
    float diffuse = max(dot(normal, lightDir), 0.0);

    float dist = length(plight.position - pos);
    
    float attenuation = 1.0f / (
        plight.constant + plight.linear * dist + plight.quadratic * dist * dist
    );

    vec3 finalLight = attenuation * diffuse * tex * plight.color;

    return finalLight;
}

vec3 pl_computeSpecular(PointLightUBO plight, vec3 pos, vec3 tex, vec3 normal) {

    vec3 lightDir   = normalize(plight.position - pos);
    vec3 viewDir    = normalize(camPos - pos);
    vec3 reflectDir = reflect(-lightDir, normal);

    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    float dist = length(plight.position - pos);

    float attenuation = 1.0f / (
        plight.constant + plight.linear * dist + plight.quadratic * dist * dist
    );

    vec3 finalLight = attenuation * spec * tex * plight.color;

    return finalLight;
}

vec3 pl_compute(PointLightUBO plight, vec3 pos, vec3 tex, vec3 normal) {

    // Diffuse
    vec3 lightDir = normalize(plight.position - pos);
    float diffuse = max(dot(normal, lightDir), 0.0);

    // Specular
    vec3 viewDir    = normalize(camPos - pos);
    vec3 reflectDir = reflect(-lightDir, normal);

    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    float dist = length(plight.position - pos);

    float attenuation = 1.0f / (
        plight.constant + plight.linear * dist + plight.quadratic * dist * dist
    );

    vec3 finalLight = attenuation * (diffuse + spec) * tex * plight.color;

    return finalLight;
}