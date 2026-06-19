#pragma once

#include "Player.hpp"
#include "Renderer.hpp"
#include "Shader.hpp"
#include "Texture.hpp"
#include "TileMap.hpp"

#include <GLFW/glfw3.h>
#include <glm/vec2.hpp>
#include <string>

class Game {
public:
    /**
     * Inicializa GLFW, janela, OpenGL, shaders, texturas e mapa.
     * Retorna false se algum recurso essencial nao puder ser criado.
     */
    bool init();

    /**
     * Executa o loop principal: le eventos, atualiza o estado, desenha e troca buffers.
     */
    void run();

private:
    enum class State {
        Running,
        Won,
        Lost
    };

    struct DrawEntity {
        float depth;
        int kind;
        int row;
        int col;
    };

    /** Carrega shaders e cria os atlas de textura usados pelo jogo. */
    bool loadContent();

    /** Recarrega o mapa TXT e volta o jogador/placar para o estado inicial. */
    void resetGame();

    /** Atualiza entrada, movimento, regras de fim de jogo e titulo da janela. */
    void update(float dt);

    /** Desenha tiles, itens, objetos e personagem na ordem visual correta. */
    void render();

    /** Converte teclado em deslocamento de linha/coluna nas 8 direcoes. */
    void handleInput();

    /** Aplica regras quando o jogador termina de chegar ao centro de um tile. */
    void onPlayerArrived();

    /** Atualiza a barra de titulo com placar, controles e estado do jogo. */
    void updateTitle();

    /** Converte linha/coluna do mapa para coordenadas X/Y na tela isometrica. */
    glm::vec2 tileCenter(float row, float col) const;

    /** Monta caminhos absolutos para arquivos dentro da pasta do trabalho. */
    std::string sourcePath(const std::string& relative) const;

    GLFWwindow* window_ = nullptr;
    int width_ = 1024;
    int height_ = 768;
    float originX_ = 512.0f;
    float originY_ = 86.0f;

    Shader shader_;
    Renderer renderer_;
    Texture tileAtlas_;
    Texture objectAtlas_;
    Texture playerSheet_;
    TileMap map_;
    Player player_;
    State state_ = State::Running;
    bool arrivalPending_ = false;
    int collected_ = 0;
    int totalItems_ = 0;
    double titleTimer_ = 0.0;
};
