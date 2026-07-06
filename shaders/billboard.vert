#version 330 core
layout (location = 0) in vec2 aQuadVertex;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec4 aInstance; // xyz = center, w = width scale

out vec2 TexCoord;

uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uCameraPos;
uniform float uHeightScale;

void main() {
    // Y-axis locked billboard: quad stays vertical, rotates only around Y toward camera.
    // When looking at the sky, drops appear as small dots instead of long streaks.
    vec3 worldUp = vec3(0.0, 1.0, 0.0);
    vec3 toCamera = uCameraPos - aInstance.xyz;
    toCamera.y = 0.0;
    if (dot(toCamera, toCamera) < 0.0001)
        toCamera = vec3(0.0, 0.0, 1.0);
    toCamera = normalize(toCamera);

    vec3 billboardRight = normalize(cross(worldUp, toCamera));

    float width  = aInstance.w;
    float height = aInstance.w * uHeightScale;

    // Shrink streaks when viewed from steep angles (e.g. looking at the sky).
    vec3 toCamFull = normalize(uCameraPos - aInstance.xyz);
    float steepView = abs(toCamFull.y);
    width  = mix(width,  width  * 0.25, steepView);
    height = mix(height, height * 0.10, steepView);

    vec3 worldPos = aInstance.xyz
        + billboardRight * aQuadVertex.x * width
        + worldUp      * aQuadVertex.y * height;

    gl_Position = uProjection * uView * vec4(worldPos, 1.0);
    TexCoord = aTexCoord;
}
