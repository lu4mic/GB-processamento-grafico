#include "TileMap.hpp"

#include <fstream>
#include <sstream>

namespace {
/** Remove espacos antes/depois para facilitar a leitura do TXT. */
std::string trim(const std::string& text)
{
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

/** Divide uma linha do TXT em palavras, separadas por espacos. */
std::vector<std::string> split(const std::string& line)
{
    std::istringstream ss(line);
    std::vector<std::string> tokens;
    std::string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}
}

/** Carrega o mapa e transforma o TXT em dados estruturados usados pelo jogo. */
bool TileMap::load(const std::string& path, std::string& error)
{
    std::ifstream file(path);
    if (!file) {
        error = "Nao foi possivel abrir o mapa: " + path;
        return false;
    }

    rows_ = 0;
    cols_ = 0;
    tileWidth_ = 64;
    tileHeight_ = 32;
    playerStartRow_ = 0;
    playerStartCol_ = 0;
    goalRow_ = 0;
    goalCol_ = 0;
    tiles_.clear();
    types_.clear();
    items_.clear();
    objects_.clear();

    bool readingMap = false;
    std::string raw;
    int lineNumber = 0;
    while (std::getline(file, raw)) {
        ++lineNumber;
        size_t comment = raw.find('#');
        std::string line = trim(raw.substr(0, comment));
        if (line.empty()) {
            continue;
        }

        if (readingMap) {
            if (line == "endmap") {
                readingMap = false;
                continue;
            }
            std::vector<std::string> tokens = split(line);
            std::vector<int> row;
            for (const std::string& token : tokens) {
                row.push_back(std::stoi(token));
            }
            tiles_.push_back(row);
            continue;
        }

        std::vector<std::string> tokens = split(line);
        const std::string& key = tokens[0];
        if (key == "size" && tokens.size() == 3) {
            rows_ = std::stoi(tokens[1]);
            cols_ = std::stoi(tokens[2]);
        } else if (key == "tile_size" && tokens.size() == 3) {
            tileWidth_ = std::stoi(tokens[1]);
            tileHeight_ = std::stoi(tokens[2]);
        } else if (key == "tile" && tokens.size() >= 5) {
            TileType type;
            type.id = std::stoi(tokens[1]);
            type.name = tokens[2];
            type.atlasIndex = std::stoi(tokens[3]);
            for (size_t i = 4; i < tokens.size(); ++i) {
                const std::string& flag = tokens[i];
                if (flag == "walkable") {
                    type.walkable = true;
                } else if (flag == "blocked") {
                    type.walkable = false;
                } else if (flag == "danger") {
                    type.danger = true;
                } else if (flag == "goal") {
                    type.goal = true;
                } else if (flag.rfind("swap=", 0) == 0) {
                    type.swaps = true;
                    type.swapTo = std::stoi(flag.substr(5));
                } else {
                    error = "Flag de tile desconhecida na linha " + std::to_string(lineNumber) + ": " + flag;
                    return false;
                }
            }
            types_[type.id] = type;
        } else if (key == "player" && tokens.size() == 3) {
            playerStartRow_ = std::stoi(tokens[1]);
            playerStartCol_ = std::stoi(tokens[2]);
        } else if (key == "goal" && tokens.size() == 3) {
            goalRow_ = std::stoi(tokens[1]);
            goalCol_ = std::stoi(tokens[2]);
        } else if (key == "item" && tokens.size() == 4) {
            items_.push_back({tokens[1], std::stoi(tokens[2]), std::stoi(tokens[3]), false});
        } else if (key == "object" && tokens.size() == 4) {
            objects_.push_back({tokens[1], std::stoi(tokens[2]), std::stoi(tokens[3])});
        } else if (key == "map") {
            readingMap = true;
        } else {
            error = "Comando invalido na linha " + std::to_string(lineNumber) + ": " + line;
            return false;
        }
    }

    if (readingMap) {
        error = "O bloco map nao foi fechado com endmap.";
        return false;
    }
    if (static_cast<int>(tiles_.size()) != rows_) {
        error = "Quantidade de linhas do mapa diferente de size.";
        return false;
    }
    for (const auto& row : tiles_) {
        if (static_cast<int>(row.size()) != cols_) {
            error = "Quantidade de colunas do mapa diferente de size.";
            return false;
        }
        for (int id : row) {
            if (types_.find(id) == types_.end()) {
                error = "Mapa usa tile sem definicao: " + std::to_string(id);
                return false;
            }
        }
    }
    if (!inBounds(playerStartRow_, playerStartCol_) || !isWalkable(playerStartRow_, playerStartCol_)) {
        error = "Posicao inicial do jogador invalida ou bloqueada.";
        return false;
    }
    if (!inBounds(goalRow_, goalCol_) || !isWalkable(goalRow_, goalCol_)) {
        error = "Posicao do objetivo invalida ou bloqueada.";
        return false;
    }
    return true;
}

/** Consulta o id numerico armazenado na matriz para uma celula do mapa. */
int TileMap::tileAt(int row, int col) const
{
    return tiles_[static_cast<size_t>(row)][static_cast<size_t>(col)];
}

/** Consulta as regras de um tile, como walkable, danger, goal e swap. */
const TileType& TileMap::typeFor(int id) const
{
    return types_.at(id);
}

/** Confere se a coordenada linha/coluna existe dentro da matriz. */
bool TileMap::inBounds(int row, int col) const
{
    return row >= 0 && col >= 0 && row < rows_ && col < cols_;
}

/** Usado antes do movimento para impedir entrada em agua, rochas e bordas. */
bool TileMap::isWalkable(int row, int col) const
{
    return inBounds(row, col) && typeFor(tileAt(row, col)).walkable;
}

/** Identifica tiles perigosos, como lava, depois que o jogador chega ao tile. */
bool TileMap::isDanger(int row, int col) const
{
    return inBounds(row, col) && typeFor(tileAt(row, col)).danger;
}

/** Verifica se uma celula e o portal/objetivo final do jogo. */
bool TileMap::isGoal(int row, int col) const
{
    return inBounds(row, col) && (typeFor(tileAt(row, col)).goal || (row == goalRow_ && col == goalCol_));
}

/** Aplica o mecanismo de troca de tile definido por swap=<id> no TXT. */
bool TileMap::applyTileStep(int row, int col)
{
    if (!inBounds(row, col)) {
        return false;
    }
    TileType type = typeFor(tileAt(row, col));
    if (!type.swaps) {
        return false;
    }
    tiles_[static_cast<size_t>(row)][static_cast<size_t>(col)] = type.swapTo;
    return true;
}
