#version 330 core
layout (location = 0) in vec2 aQuadVertex;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec4 aInstance; // xyz = center, w = current scale

out vec2 TexCoord;

uniform mat4 uView;
uniform mat4 uProjection;

void main() {
    vec3 worldPos = aInstance.xyz + vec3(aQuadVertex.x * aInstance.w, 0.02, aQuadVertex.y * aInstance.w);
    gl_Position = uProjection * uView * vec4(worldPos, 1.0);
    TexCoord = aTexCoord;
}
