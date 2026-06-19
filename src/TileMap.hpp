#pragma once

#include <string>
#include <unordered_map>
#include <vector>

struct TileType {
    int id = 0;
    std::string name;
    int atlasIndex = 0;
    bool walkable = false;
    bool danger = false;
    bool goal = false;
    bool swaps = false;
    int swapTo = 0;
};

struct MapItem {
    std::string type;
    int row = 0;
    int col = 0;
    bool collected = false;
};

struct MapObject {
    std::string type;
    int row = 0;
    int col = 0;
};

class TileMap {
public:
    /**
     * Carrega e valida o arquivo TXT do mapa.
     * Preenche dimensoes, tipos de tile, matriz, itens, objetos, jogador e objetivo.
     */
    bool load(const std::string& path, std::string& error);

    /** Retorna a quantidade de linhas do mapa. */
    int rows() const { return rows_; }
    /** Retorna a quantidade de colunas do mapa. */
    int cols() const { return cols_; }
    /** Retorna a largura visual de cada tile em pixels. */
    int tileWidth() const { return tileWidth_; }
    /** Retorna a altura visual de cada tile em pixels. */
    int tileHeight() const { return tileHeight_; }
    /** Retorna a linha inicial do jogador lida do TXT. */
    int playerStartRow() const { return playerStartRow_; }
    /** Retorna a coluna inicial do jogador lida do TXT. */
    int playerStartCol() const { return playerStartCol_; }
    /** Retorna a linha do objetivo final lida do TXT. */
    int goalRow() const { return goalRow_; }
    /** Retorna a coluna do objetivo final lida do TXT. */
    int goalCol() const { return goalCol_; }

    /** Retorna a lista de itens coletaveis para leitura. */
    const std::vector<MapItem>& items() const { return items_; }
    /** Retorna a lista de itens para que o jogo marque cristais como coletados. */
    std::vector<MapItem>& items() { return items_; }
    /** Retorna os objetos decorativos posicionados pelo TXT. */
    const std::vector<MapObject>& objects() const { return objects_; }

    /** Retorna o id do tile em uma posicao valida da matriz. */
    int tileAt(int row, int col) const;
    /** Retorna as propriedades associadas a um id de tile. */
    const TileType& typeFor(int id) const;
    /** Diz se uma linha/coluna esta dentro dos limites do mapa. */
    bool inBounds(int row, int col) const;
    /** Diz se o jogador pode pisar em uma posicao. */
    bool isWalkable(int row, int col) const;
    /** Diz se uma posicao causa derrota, como lava. */
    bool isDanger(int row, int col) const;
    /** Diz se uma posicao conta como objetivo final. */
    bool isGoal(int row, int col) const;
    /** Troca o tile pisado quando ele possui a flag swap=<id>. */
    bool applyTileStep(int row, int col);

private:
    int rows_ = 0;
    int cols_ = 0;
    int tileWidth_ = 64;
    int tileHeight_ = 32;
    int playerStartRow_ = 0;
    int playerStartCol_ = 0;
    int goalRow_ = 0;
    int goalCol_ = 0;
    std::vector<std::vector<int>> tiles_;
    std::unordered_map<int, TileType> types_;
    std::vector<MapItem> items_;
    std::vector<MapObject> objects_;
};
