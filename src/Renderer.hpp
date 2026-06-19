#pragma once

#include "Shader.hpp"
#include "Texture.hpp"

class Renderer {
public:
    struct UV {
        float u0;
        float v0;
        float u1;
        float v1;
    };

    Renderer() = default;
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    /** Cria o VBO e localiza os atributos do shader usados pelo desenho. */
    void init(const Shader& shader);

    /**
     * Desenha um retangulo texturizado na tela.
     * O parametro uv seleciona qual pedaco do atlas sera usado.
     */
    void drawQuad(const Texture& texture, float x, float y, float w, float h, UV uv, bool flipX = false);

private:
    unsigned int vbo_ = 0;
    int posLocation_ = -1;
    int uvLocation_ = -1;
};
