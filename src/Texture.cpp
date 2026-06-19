#include "Texture.hpp"

#include "GLApi.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace {
constexpr unsigned char KeyR = 255;
constexpr unsigned char KeyG = 0;
constexpr unsigned char KeyB = 255;

struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

/** Escreve um pixel RGB se a coordenada estiver dentro da imagem. */
void setPixel(std::vector<unsigned char>& pixels, int width, int height, int x, int y, Color color)
{
    if (x < 0 || y < 0 || x >= width || y >= height) {
        return;
    }
    size_t index = static_cast<size_t>((y * width + x) * 3);
    pixels[index + 0] = color.r;
    pixels[index + 1] = color.g;
    pixels[index + 2] = color.b;
}

/** Preenche um retangulo simples; usado para montar sprites pixel-art no codigo. */
void fillRect(std::vector<unsigned char>& pixels, int width, int height, int x0, int y0, int w, int h, Color color)
{
    for (int y = y0; y < y0 + h; ++y) {
        for (int x = x0; x < x0 + w; ++x) {
            setPixel(pixels, width, height, x, y, color);
        }
    }
}

/** Desenha um tile em formato de losango dentro do atlas isometrico. */
void drawDiamond(std::vector<unsigned char>& pixels, int atlasW, int atlasH, int frame, int tileW, int tileH, Color base, Color edge)
{
    int ox = frame * tileW;
    float cx = ox + tileW * 0.5f;
    float cy = tileH * 0.5f;
    float halfW = tileW * 0.5f - 1.0f;
    float halfH = tileH * 0.5f - 1.0f;

    for (int y = 0; y < tileH; ++y) {
        for (int x = 0; x < tileW; ++x) {
            float nx = std::abs((ox + x - cx) / halfW);
            float ny = std::abs((y - cy) / halfH);
            if (nx + ny <= 1.0f) {
                float shade = 1.0f - (static_cast<float>(y) / static_cast<float>(tileH)) * 0.22f;
                Color color{
                    static_cast<unsigned char>(std::clamp(base.r * shade, 0.0f, 255.0f)),
                    static_cast<unsigned char>(std::clamp(base.g * shade, 0.0f, 255.0f)),
                    static_cast<unsigned char>(std::clamp(base.b * shade, 0.0f, 255.0f)),
                };
                setPixel(pixels, atlasW, atlasH, ox + x, y, color);
                if (nx + ny > 0.91f) {
                    setPixel(pixels, atlasW, atlasH, ox + x, y, edge);
                }
            }
        }
    }
}

/** Desenha circulos simples para criar cabeca, folhas e detalhes dos objetos. */
void drawCircle(std::vector<unsigned char>& pixels, int width, int height, int cx, int cy, int radius, Color color)
{
    int r2 = radius * radius;
    for (int y = cy - radius; y <= cy + radius; ++y) {
        for (int x = cx - radius; x <= cx + radius; ++x) {
            int dx = x - cx;
            int dy = y - cy;
            if (dx * dx + dy * dy <= r2) {
                setPixel(pixels, width, height, x, y, color);
            }
        }
    }
}
}

/** Libera a textura OpenGL quando o objeto deixa de existir. */
Texture::~Texture()
{
    if (id_ != 0) {
        glDeleteTextures(1, &id_);
    }
}

/** Construtor de movimento: transfere o id OpenGL sem duplicar o recurso. */
Texture::Texture(Texture&& other) noexcept
{
    *this = std::move(other);
}

/** Operador de movimento: libera a textura antiga e assume a textura recebida. */
Texture& Texture::operator=(Texture&& other) noexcept
{
    if (this != &other) {
        if (id_ != 0) {
            glDeleteTextures(1, &id_);
        }
        id_ = other.id_;
        width_ = other.width_;
        height_ = other.height_;
        other.id_ = 0;
        other.width_ = 0;
        other.height_ = 0;
    }
    return *this;
}

/** Envia pixels RGB criados em memoria para uma textura real da GPU. */
void Texture::createFromRGB(int width, int height, const std::vector<unsigned char>& pixels)
{
    width_ = width;
    height_ = height;
    glGenTextures(1, &id_);
    glBindTexture(GL_TEXTURE_2D, id_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width_, height_, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
}

/** Ativa a textura na unidade indicada para o shader amostrar. */
void Texture::bind(int unit) const
{
    glapi.ActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id_);
}

/** Cria os 7 tiles do jogo: grama, agua, lava, rune, flor, rocha e portal. */
Texture Texture::createTileAtlas(int tileWidth, int tileHeight)
{
    int frames = 7;
    int width = tileWidth * frames;
    int height = tileHeight;
    std::vector<unsigned char> pixels(static_cast<size_t>(width * height * 3), 0);
    for (int i = 0; i < width * height; ++i) {
        pixels[static_cast<size_t>(i * 3 + 0)] = KeyR;
        pixels[static_cast<size_t>(i * 3 + 1)] = KeyG;
        pixels[static_cast<size_t>(i * 3 + 2)] = KeyB;
    }

    drawDiamond(pixels, width, height, 0, tileWidth, tileHeight, {68, 156, 89}, {35, 96, 64});
    drawDiamond(pixels, width, height, 1, tileWidth, tileHeight, {46, 112, 180}, {31, 75, 130});
    drawDiamond(pixels, width, height, 2, tileWidth, tileHeight, {218, 68, 45}, {96, 35, 35});
    drawDiamond(pixels, width, height, 3, tileWidth, tileHeight, {103, 79, 176}, {58, 47, 117});
    drawDiamond(pixels, width, height, 4, tileWidth, tileHeight, {93, 190, 118}, {38, 122, 75});
    drawDiamond(pixels, width, height, 5, tileWidth, tileHeight, {115, 118, 122}, {66, 69, 73});
    drawDiamond(pixels, width, height, 6, tileWidth, tileHeight, {41, 196, 190}, {23, 95, 124});

    Texture texture;
    texture.createFromRGB(width, height, pixels);
    return texture;
}

/** Cria o atlas de objetos do mapa: cristais coletaveis e arvores decorativas. */
Texture Texture::createObjectAtlas()
{
    int width = 128;
    int height = 80;
    std::vector<unsigned char> pixels(static_cast<size_t>(width * height * 3), 0);
    for (int i = 0; i < width * height; ++i) {
        pixels[static_cast<size_t>(i * 3 + 0)] = KeyR;
        pixels[static_cast<size_t>(i * 3 + 1)] = KeyG;
        pixels[static_cast<size_t>(i * 3 + 2)] = KeyB;
    }

    for (int y = 8; y < 34; ++y) {
        for (int x = 8; x < 34; ++x) {
            int dx = std::abs(x - 21);
            int dy = std::abs(y - 21);
            if (dx + dy < 15) {
                setPixel(pixels, width, height, x, y, {105, 232, 241});
            }
            if (dx + dy == 15) {
                setPixel(pixels, width, height, x, y, {35, 119, 154});
            }
        }
    }
    fillRect(pixels, width, height, 84, 46, 8, 28, {102, 69, 42});
    drawCircle(pixels, width, height, 88, 34, 24, {42, 128, 75});
    drawCircle(pixels, width, height, 76, 45, 18, {58, 151, 82});
    drawCircle(pixels, width, height, 101, 45, 18, {32, 107, 68});

    Texture texture;
    texture.createFromRGB(width, height, pixels);
    return texture;
}

/** Cria a sprite sheet da personagem com quatro frames de animacao. */
Texture Texture::createPlayerSheet()
{
    int frameW = 32;
    int frameH = 48;
    int frames = 4;
    int width = frameW * frames;
    int height = frameH;
    std::vector<unsigned char> pixels(static_cast<size_t>(width * height * 3), 0);
    for (int i = 0; i < width * height; ++i) {
        pixels[static_cast<size_t>(i * 3 + 0)] = KeyR;
        pixels[static_cast<size_t>(i * 3 + 1)] = KeyG;
        pixels[static_cast<size_t>(i * 3 + 2)] = KeyB;
    }

    for (int f = 0; f < frames; ++f) {
        int ox = f * frameW;
        int legShift = (f == 1) ? -3 : (f == 3 ? 3 : 0);
        fillRect(pixels, width, height, ox + 11, 21, 10, 14, {132, 64, 166});
        fillRect(pixels, width, height, ox + 10, 29, 12, 8, {102, 47, 139});
        fillRect(pixels, width, height, ox + 9 + legShift, 36, 5, 8, {42, 53, 88});
        fillRect(pixels, width, height, ox + 18 - legShift, 36, 5, 8, {42, 53, 88});
        fillRect(pixels, width, height, ox + 7, 23, 5, 12, {221, 170, 105});
        fillRect(pixels, width, height, ox + 21, 23, 5, 12, {221, 170, 105});
        drawCircle(pixels, width, height, ox + 16, 13, 8, {223, 171, 112});
        drawCircle(pixels, width, height, ox + 16, 10, 9, {59, 38, 32});
        fillRect(pixels, width, height, ox + 8, 9, 16, 5, {59, 38, 32});
        fillRect(pixels, width, height, ox + 6, 13, 5, 13, {59, 38, 32});
        fillRect(pixels, width, height, ox + 22, 13, 5, 13, {59, 38, 32});
        drawCircle(pixels, width, height, ox + 16, 14, 7, {223, 171, 112});
        fillRect(pixels, width, height, ox + 11, 8, 11, 3, {92, 58, 40});
        setPixel(pixels, width, height, ox + 13, 14, {21, 25, 28});
        setPixel(pixels, width, height, ox + 20, 14, {21, 25, 28});
        setPixel(pixels, width, height, ox + 16, 18, {126, 68, 76});
        fillRect(pixels, width, height, ox + 8, 44, 7, 2, {38, 34, 33});
        fillRect(pixels, width, height, ox + 18, 44, 7, 2, {38, 34, 33});
    }

    Texture texture;
    texture.createFromRGB(width, height, pixels);
    return texture;
}
