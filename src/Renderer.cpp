#include "Renderer.hpp"

#include "GLApi.hpp"

/** Libera o VBO usado para enviar vertices ao OpenGL. */
Renderer::~Renderer()
{
    if (vbo_ != 0) {
        glapi.DeleteBuffers(1, &vbo_);
    }
}

/** Prepara o renderizador pegando as posicoes dos atributos e criando o buffer. */
void Renderer::init(const Shader& shader)
{
    posLocation_ = shader.attrib("aPos");
    uvLocation_ = shader.attrib("aUV");
    glapi.GenBuffers(1, &vbo_);
}

/** Desenha um quad texturizado; todos os tiles, objetos e sprites usam esta funcao. */
void Renderer::drawQuad(const Texture& texture, float x, float y, float w, float h, UV uv, bool flipX)
{
    if (flipX) {
        std::swap(uv.u0, uv.u1);
    }

    float vertices[] = {
        x,     y,     uv.u0, uv.v0,
        x + w, y,     uv.u1, uv.v0,
        x + w, y + h, uv.u1, uv.v1,
        x,     y,     uv.u0, uv.v0,
        x + w, y + h, uv.u1, uv.v1,
        x,     y + h, uv.u0, uv.v1,
    };

    texture.bind(0);
    glapi.BindBuffer(GL_ARRAY_BUFFER, vbo_);
    glapi.BufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

    glapi.EnableVertexAttribArray(static_cast<unsigned int>(posLocation_));
    glapi.VertexAttribPointer(static_cast<unsigned int>(posLocation_), 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
    glapi.EnableVertexAttribArray(static_cast<unsigned int>(uvLocation_));
    glapi.VertexAttribPointer(static_cast<unsigned int>(uvLocation_), 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void*>(2 * sizeof(float)));

    glDrawArrays(GL_TRIANGLES, 0, 6);
}
