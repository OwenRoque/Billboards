#version 330 core
in vec2 TexCoord;
flat in int vAnimCounter;

out vec4 FragColor;

uniform sampler2D uTexture;
uniform int uFrameCount;
uniform int uAnimTickSpeed;
uniform vec4 uTint;

void main() {
    int frame = (vAnimCounter / uAnimTickSpeed) % uFrameCount;

    // 1000 x 100 spritesheet, 5 frames x 200 px — UV frame pick in fragment shader
    float frameWidth = 1.0 / float(uFrameCount);
    vec2 uv;
    uv.x = float(frame) * frameWidth + TexCoord.x * frameWidth;
    uv.y = TexCoord.y;

    vec4 tex = texture(uTexture, uv);

    // Fade lower edge into ground; emphasize bright spray above center
    float groundFade = smoothstep(0.0, 0.12, TexCoord.y);
    float heightGlow = 0.65 + 0.35 * TexCoord.y;

    if (tex.a * groundFade < 0.04) discard;
    FragColor = vec4(tex.rgb * heightGlow, tex.a * groundFade) * uTint;
}
