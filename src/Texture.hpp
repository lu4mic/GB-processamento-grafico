#pragma once

#include <string>
#include <vector>

class Texture {
public:
    Texture() = default;
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    /** Move uma textura sem duplicar o id interno do OpenGL. */
    Texture(Texture&& other) noexcept;
    /** Transfere uma textura existente para este objeto. */
    Texture& operator=(Texture&& other) noexcept;

    /** Cria uma textura OpenGL a partir de pixels RGB em memoria. */
    void createFromRGB(int width, int height, const std::vector<unsigned char>& pixels);
    /** Liga a textura em uma unidade para o shader usar no desenho. */
    void bind(int unit = 0) const;

    /** Retorna o id interno da textura OpenGL. */
    unsigned int id() const { return id_; }
    /** Retorna a largura da textura em pixels. */
    int width() const { return width_; }
    /** Retorna a altura da textura em pixels. */
    int height() const { return height_; }

    /** Gera proceduralmente o atlas dos tiles isometricos. */
    static Texture createTileAtlas(int tileWidth, int tileHeight);
    /** Gera proceduralmente o atlas de cristais e arvores. */
    static Texture createObjectAtlas();
    /** Gera proceduralmente o sprite sheet animado da personagem. */
    static Texture createPlayerSheet();

private:
    unsigned int id_ = 0;
    int width_ = 0;
    int height_ = 0;
};
