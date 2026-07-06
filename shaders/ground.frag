#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D uTexture;
uniform float uTiling;

void main() {
    FragColor = texture(uTexture, TexCoord * uTiling);
}
