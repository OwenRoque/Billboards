#version 330 core
layout (location = 0) in vec2 aQuadVertex;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec4 aInstance; // xyz = ground impact, w = modulus anim counter

out vec2 TexCoord;
flat out int vAnimCounter;

uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uCameraPos;
uniform vec2 uSplashSize; // full width and height in world units

void main() {
    // Vertical Y-locked billboard anchored to the ground.
    // Texture Y points up in world space → upward splash illusion in 2D.
    vec3 worldUp = vec3(0.0, 1.0, 0.0);
    vec3 toCamera = uCameraPos - aInstance.xyz;
    toCamera.y = 0.0;
    if (dot(toCamera, toCamera) < 0.0001)
        toCamera = vec3(0.0, 0.0, 1.0);
    toCamera = normalize(toCamera);
    vec3 billboardRight = normalize(cross(worldUp, toCamera));

    float halfH = uSplashSize.y * 0.5;
    vec3 center = aInstance.xyz + vec3(0.0, halfH, 0.0);

    vec3 worldPos = center
        + billboardRight * aQuadVertex.x * uSplashSize.x
        + worldUp      * aQuadVertex.y * uSplashSize.y;

    gl_Position = uProjection * uView * vec4(worldPos, 1.0);
    TexCoord = aTexCoord;
    vAnimCounter = int(aInstance.w);
}
