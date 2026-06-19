#version 120

uniform sampler2D uTexture;

varying vec2 vUV;

void main()
{
    // Busca a cor da textura no ponto UV recebido do vertex shader.
    vec4 texel = texture2D(uTexture, vUV);

    // Magenta puro e usado como cor-chave transparente nas texturas procedurais.
    if (texel.r > 0.95 && texel.g < 0.05 && texel.b > 0.95) {
        discard;
    }

    // Qualquer outra cor aparece normalmente na tela.
    gl_FragColor = texel;
}
