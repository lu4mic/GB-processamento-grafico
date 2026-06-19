#version 120

attribute vec2 aPos;
attribute vec2 aUV;

uniform mat4 uProjection;

varying vec2 vUV;

void main()
{
    // Converte a posicao em pixels para o espaco normalizado que o OpenGL entende.
    gl_Position = uProjection * vec4(aPos, 0.0, 1.0);

    // Repassa a coordenada de textura para o fragment shader escolher o pixel certo.
    vUV = aUV;
}
