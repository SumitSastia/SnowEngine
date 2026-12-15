#version 450 core

in vec2 vTexCords;
out vec4 FragColor;

uniform sampler2D screen;

vec3 linearToSRGB(vec3 color) {

    vec3 low = color * 12.92f;

    vec3 high = 1.055f * pow(color, vec3(1.0f / 2.4f)) - 0.055f;

    return mix(
        high,
        low,
        lessThanEqual(color, vec3(0.0031308f))
    );
}

void main() {

	const float gamma = 2.2f;
	vec3 tex = texture(screen, vTexCords).rgb;
	
	// tex = tex / (tex + vec3(1.0));
	// tex = pow(tex, vec3(1.0f / gamma));

	// FragColor = vec4(tex, 1.0f);
	FragColor = vec4(linearToSRGB(tex), 1.0f);
}