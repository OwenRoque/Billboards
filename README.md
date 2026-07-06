# Simulación de Lluvia con Billboarding (OpenGL + C++)

## Lógica de implementación

### 1. Gotas de lluvia (quad-billboarding)

Cada gota es un quad texturizado con `rain_drop.png`. Se renderiza con **billboarding bloqueado al eje Y**: el quad permanece vertical en el mundo y solo rota en el plano horizontal para orientarse hacia la cámara.

```glsl
vec3 toCamera = uCameraPos - center;
toCamera.y = 0.0;
vec3 billboardRight = normalize(cross(vec3(0,1,0), normalize(toCamera)));
worldPos = center + billboardRight * localX * width + vec3(0,1,0) * localY * height;
```

Cuando la cámara mira con un ángulo muy inclinado (por ejemplo, al cielo), el shader reduce ancho y alto de la gota (`steepView`) para que se vea como un punto o línea corta en lugar de una barra larga.

### 2. Volumen de lluvia que sigue a la cámara

Hay **4000 gotas** dentro de un cilindro de radio `FOLLOW_RADIUS = 18` centrado en la posición de la cámara:

1. Al crear o reiniciar una gota, su posición XZ es aleatoria en un disco: `cameraPos + (cos θ, sin θ) * random(0, R)`.
2. La altura Y se asigna entre `RESET_HEIGHT_MIN` y `RESET_HEIGHT_MAX` por encima de la cámara.
3. Si una gota sale del radio durante la caída, se reubica hacia el borde interior del cilindro.

### 3. Física de caída

Por cada frame con `dt`:

```
acceleration = GRAVITY          // -18.0
velocityY   += acceleration * dt
velocityY   *= exp(-AIR_FRICTION * dt)   // arrastre del aire (1.8)
position.y  += velocityY * dt
```

### 4. Ciclo de impacto y reinicio

Cuando `position.y <= GROUND_Y` (suelo en Y = 0):

1. Se registra el punto de impacto `(x, 0, z)`.
2. Se activa un **splash** en esa posición.
3. Se activa un **ripple ring** en esa posición.
4. La gota se reinicia arriba del volumen con nueva posición aleatoria y velocidad vertical negativa.

> *"Once each droplet hits the ground, its y-position is reset up at a specified value and the cycle continues."*

### 5. Splash (spritesheet en fragment shader)

Al impactar, se dibuja un quad en la superficie con la textura `splash_sheet.png`:

- Tamaño: **1000 × 100 px**, **5 frames** en fila (200 × 100 px cada frame).
- El quad usa **billboard vertical bloqueado al eje Y**, con la **base anclada al suelo**.
- La textura está en vista lateral: abajo = charco/línea de impacto, arriba = corona y gotas que salen hacia arriba (ilusión 3D en 2D).
- Pool de hasta 256 splashes reutilizables.
- Un **contador módulo** (`modCounter`) se incrementa cada tick de actualización.
- El **fragment shader** calcula el frame y las UVs:

```glsl
int frame = (vAnimCounter / uAnimTickSpeed) % uFrameCount;
float frameWidth = 1.0 / float(uFrameCount);
uv.x = float(frame) * frameWidth + TexCoord.x * frameWidth;
uv.y = TexCoord.y;
```

- La velocidad de la animación se controla con `ANIM_TICK_SPEED` (más ticks por frame = animación más lenta).
- El splash se desactiva cuando `modCounter >= FRAME_COUNT * ANIM_TICK_SPEED`.

### 6. Ripple ring

- Textura `ripple.png` sobre un quad **horizontal** en el plano XZ (anillo en el suelo).
- Al mirar desde arriba se ve circular; al mirar al horizonte se proyecta como elipse (perspectiva correcta del suelo).
- Escala de `startScale` → `endScale` durante ~0.6 s con alpha decreciente.
- Pool de hasta 200 ripples reutilizables.

### 7. Escena

- Plano de suelo texturizado con `ground.jpg` que sigue la cámara en XZ.
- Tiling de textura para simular asfalto mojado.

### 8. Renderizado

Orden por frame:

1. Suelo (opaco, depth write activo).
2. Gotas de lluvia (alpha blending).
3. Splashes (alpha blending aditivo).
4. Ripples (alpha blending).
5. Transparencias con `glDepthMask(GL_FALSE)`.

Cada sistema (lluvia, splash, ripple) usa **instanced rendering**: un quad base y un VBO de instancias (`glDrawElementsInstanced`) con datos por partícula (posición, escala o contador de animación).
