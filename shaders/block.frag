#version 330 core

in vec3 vNormal;
in vec2 vUv;

uniform sampler2D uAtlas;

out vec4 FragColor;

void main() {
    vec4 texColor = texture(uAtlas, vUv);
    if (texColor.a < 0.1) {
        discard;
    }

    // Cheap directional shading so faces read as distinct without full lighting.
    vec3 lightDir = normalize(vec3(0.4, 1.0, 0.3));
    float diffuse = max(dot(normalize(vNormal), lightDir), 0.0);
    float ambient = 0.55;
    float shade = ambient + (1.0 - ambient) * diffuse;

    FragColor = vec4(texColor.rgb * shade, texColor.a);
}
