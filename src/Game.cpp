#include "Game.hpp"

#include "GLApi.hpp"

#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
constexpr int ObjectCrystal = 0;
constexpr int ObjectTree = 1;
constexpr int EntityItem = 0;
constexpr int EntityObject = 1;
constexpr int EntityPlayer = 2;

/** Calcula as coordenadas UV de um frame dentro de um atlas dividido em partes
 * iguais. */
Renderer::UV atlasUV(int frame, int frames) {
    float step = 1.0f / static_cast<float>(frames);
    return {frame * step, 0.0f, (frame + 1) * step, 1.0f};
}

/** Escolhe a metade do atlas de objetos: cristal na esquerda, arvore na
 * direita. */
Renderer::UV objectUV(int index) {
    float u0 = index == ObjectCrystal ? 0.0f : 0.5f;
    float u1 = index == ObjectCrystal ? 0.5f : 1.0f;
    return {u0, 0.0f, u1, 1.0f};
}
} // namespace

/** Inicializa janela, contexto OpenGL, recursos graficos e primeiro estado do
 * jogo. */
bool Game::init() {
    if (!glfwInit()) {
        std::cerr << "Falha ao inicializar GLFW.\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
    window_ =
        glfwCreateWindow(width_, height_, "Ilha Isometrica", nullptr, nullptr);
    if (!window_) {
        std::cerr << "Falha ao criar janela GLFW.\n";
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);

    if (!glapi.load()) {
        std::cerr
            << "Nao foi possivel carregar as funcoes OpenGL necessarias.\n";
        return false;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glClearColor(0.09f, 0.10f, 0.12f, 1.0f);

    if (!loadContent()) {
        return false;
    }
    resetGame();
    return true;
}

/** Carrega shaders e cria texturas procedurais usadas para desenhar a cena. */
bool Game::loadContent() {
    std::string error;
    if (!shader_.loadFromFiles(sourcePath("shaders/tile.vert"),
                               sourcePath("shaders/tile.frag"), error)) {
        std::cerr << error << "\n";
        return false;
    }

    shader_.use();
    shader_.setInt("uTexture", 0);
    renderer_.init(shader_);

    tileAtlas_ = Texture::createTileAtlas(64, 32);
    objectAtlas_ = Texture::createObjectAtlas();
    playerSheet_ = Texture::createPlayerSheet();
    return true;
}

/** Recarrega o TXT e reinicia jogador, pontuacao e estado. */
void Game::resetGame() {
    std::string error;
    if (!map_.load(sourcePath("config/map.txt"), error)) {
        throw std::runtime_error(error);
    }
    player_.reset(map_.playerStartRow(), map_.playerStartCol());
    state_ = State::Running;
    arrivalPending_ = false;
    collected_ = 0;
    totalItems_ = static_cast<int>(map_.items().size());
    updateTitle();
}

/** Mantem o jogo rodando enquanto a janela esta aberta. */
void Game::run() {
    double lastTime = glfwGetTime();
    while (!glfwWindowShouldClose(window_)) {
        double now = glfwGetTime();
        float dt = static_cast<float>(now - lastTime);
        lastTime = now;

        glfwPollEvents();
        update(dt);
        render();
        glfwSwapBuffers(window_);
    }
    glfwDestroyWindow(window_);
    glfwTerminate();
}

/** Atualiza input, movimento, chegada em tiles e mensagens da janela. */
void Game::update(float dt) {
    glfwGetFramebufferSize(window_, &width_, &height_);
    originX_ = width_ * 0.5f;
    originY_ = 86.0f;

    if (glfwGetKey(window_, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window_, GLFW_TRUE);
    }
    if (glfwGetKey(window_, GLFW_KEY_R) == GLFW_PRESS &&
        state_ != State::Running) {
        resetGame();
    }

    if (state_ == State::Running) {
        handleInput();
        bool wasMoving = player_.moving();
        player_.update(dt);
        if (wasMoving && !player_.moving()) {
            arrivalPending_ = true;
        }
        if (arrivalPending_) {
            onPlayerArrived();
            arrivalPending_ = false;
        }
    }

    titleTimer_ += dt;
    if (titleTimer_ > 0.25) {
        updateTitle();
        titleTimer_ = 0.0;
    }
}

/** Le teclado e tenta iniciar movimento em uma das oito direcoes do tilemap. */
void Game::handleInput() {
    if (player_.moving()) {
        return;
    }

    int dRow = 0;
    int dCol = 0;

    if (glfwGetKey(window_, GLFW_KEY_Q) == GLFW_PRESS) {
        dRow = -1;
        dCol = -1;
    } else if (glfwGetKey(window_, GLFW_KEY_E) == GLFW_PRESS) {
        dRow = -1;
        dCol = 1;
    } else if (glfwGetKey(window_, GLFW_KEY_Z) == GLFW_PRESS) {
        dRow = 1;
        dCol = -1;
    } else if (glfwGetKey(window_, GLFW_KEY_C) == GLFW_PRESS) {
        dRow = 1;
        dCol = 1;
    } else {
        if (glfwGetKey(window_, GLFW_KEY_W) == GLFW_PRESS ||
            glfwGetKey(window_, GLFW_KEY_UP) == GLFW_PRESS) {
            dRow -= 1;
        }
        if (glfwGetKey(window_, GLFW_KEY_S) == GLFW_PRESS ||
            glfwGetKey(window_, GLFW_KEY_DOWN) == GLFW_PRESS) {
            dRow += 1;
        }
        if (glfwGetKey(window_, GLFW_KEY_A) == GLFW_PRESS ||
            glfwGetKey(window_, GLFW_KEY_LEFT) == GLFW_PRESS) {
            dCol -= 1;
        }
        if (glfwGetKey(window_, GLFW_KEY_D) == GLFW_PRESS ||
            glfwGetKey(window_, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            dCol += 1;
        }
    }

    dRow = std::clamp(dRow, -1, 1);
    dCol = std::clamp(dCol, -1, 1);
    if (dRow == 0 && dCol == 0) {
        return;
    }

    int nextRow = player_.row() + dRow;
    int nextCol = player_.col() + dCol;
    if (map_.isWalkable(nextRow, nextCol)) {
        player_.startMove(dRow, dCol);
    }
}

/** Executa coleta, perigo, troca de tile e vitoria quando o jogador chega ao
 * destino. */
void Game::onPlayerArrived() {
    int row = player_.row();
    int col = player_.col();

    for (MapItem &item : map_.items()) {
        if (!item.collected && item.row == row && item.col == col) {
            item.collected = true;
            ++collected_;
        }
    }

    if (map_.isDanger(row, col)) {
        state_ = State::Lost;
        updateTitle();
        return;
    }

    map_.applyTileStep(row, col);

    if (collected_ == totalItems_ && map_.isGoal(row, col)) {
        state_ = State::Won;
        updateTitle();
    }
}

/** Desenha primeiro os tiles e depois entidades ordenadas pela profundidade
 * isometrica. */
void Game::render() {
    glViewport(0, 0, width_, height_);
    glClear(GL_COLOR_BUFFER_BIT);

    glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(width_),
                                      static_cast<float>(height_), 0.0f);
    shader_.use();
    shader_.setMat4("uProjection", projection);

    for (int sum = 0; sum <= map_.rows() + map_.cols() - 2; ++sum) {
        for (int row = 0; row < map_.rows(); ++row) {
            int col = sum - row;
            if (!map_.inBounds(row, col)) {
                continue;
            }
            int tileId = map_.tileAt(row, col);
            const TileType &type = map_.typeFor(tileId);
            glm::vec2 center =
                tileCenter(static_cast<float>(row), static_cast<float>(col));
            renderer_.drawQuad(tileAtlas_, center.x - map_.tileWidth() * 0.5f,
                               center.y - map_.tileHeight() * 0.5f,
                               static_cast<float>(map_.tileWidth()),
                               static_cast<float>(map_.tileHeight()),
                               atlasUV(type.atlasIndex, 7));
        }
    }

    std::vector<DrawEntity> entities;
    for (const MapItem &item : map_.items()) {
        if (!item.collected) {
            entities.push_back({static_cast<float>(item.row + item.col) + 0.15f,
                                EntityItem, item.row, item.col});
        }
    }
    for (const MapObject &object : map_.objects()) {
        entities.push_back({static_cast<float>(object.row + object.col) + 0.45f,
                            EntityObject, object.row, object.col});
    }
    entities.push_back({player_.renderRow() + player_.renderCol() + 0.35f,
                        EntityPlayer, player_.row(), player_.col()});

    std::sort(entities.begin(), entities.end(),
              [](const DrawEntity &a, const DrawEntity &b) {
                  if (a.depth == b.depth) {
                      return a.kind < b.kind;
                  }
                  return a.depth < b.depth;
              });

    for (const DrawEntity &entity : entities) {
        if (entity.kind == EntityItem) {
            glm::vec2 center = tileCenter(static_cast<float>(entity.row),
                                          static_cast<float>(entity.col));
            renderer_.drawQuad(objectAtlas_, center.x - 16.0f, center.y - 30.0f,
                               32.0f, 32.0f, objectUV(ObjectCrystal));
        } else if (entity.kind == EntityObject) {
            glm::vec2 center = tileCenter(static_cast<float>(entity.row),
                                          static_cast<float>(entity.col));
            renderer_.drawQuad(objectAtlas_, center.x - 32.0f, center.y - 72.0f,
                               64.0f, 80.0f, objectUV(ObjectTree));
        } else {
            glm::vec2 center =
                tileCenter(player_.renderRow(), player_.renderCol());
            renderer_.drawQuad(playerSheet_, center.x - 20.0f, center.y - 48.0f,
                               40.0f, 56.0f, atlasUV(player_.frame(), 4),
                               player_.facingLeft());
        }
    }
}

/** Usa o titulo da janela como HUD simples para placar e estado de fim de jogo.
 */
void Game::updateTitle() {
    std::ostringstream title;
    title << "Ilha Isometrica - cristais " << collected_ << "/" << totalItems_;
    if (state_ == State::Running) {
        title << " - WASD/setas, Q/E/Z/C diagonais";
    } else if (state_ == State::Won) {
        title << " - VITORIA! pressione R";
    } else {
        title << " - DERROTA na lava! pressione R";
    }
    glfwSetWindowTitle(window_, title.str().c_str());
}

/** Formula isometrica diamond: converte matriz linha/coluna para ponto central
 * na tela. */
glm::vec2 Game::tileCenter(float row, float col) const {
    float tw2 = map_.tileWidth() * 0.5f;
    float th2 = map_.tileHeight() * 0.5f;
    return {originX_ + (col - row) * tw2, originY_ + (col + row) * th2};
}

/** Garante que arquivos config/shaders sejam encontrados mesmo executando de
 * outra pasta. */
std::string Game::sourcePath(const std::string &relative) const {
    return std::string(GB_TILEMAP_SOURCE_DIR) + "/" + relative;
}
