#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D uTexture;
uniform vec4 uTint;

void main() {
    vec4 tex = texture(uTexture, TexCoord);
    if (tex.a < 0.05) discard;
    FragColor = tex * uTint;
}
