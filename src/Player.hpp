#pragma once

class Player {
public:
    /** Coloca o jogador em uma posicao inicial e limpa animacao/movimento. */
    void reset(int row, int col);
    /** Inicia um movimento de centro a centro usando deslocamento de linha/coluna. */
    void startMove(int dRow, int dCol);
    /** Avanca a interpolacao do movimento e troca frames da animacao. */
    void update(float dt);

    /** Linha logica atual do jogador. */
    int row() const { return row_; }
    /** Coluna logica atual do jogador. */
    int col() const { return col_; }
    /** Linha destino durante um movimento. */
    int targetRow() const { return targetRow_; }
    /** Coluna destino durante um movimento. */
    int targetCol() const { return targetCol_; }
    /** Indica se o jogador esta se deslocando entre dois tiles. */
    bool moving() const { return moving_; }
    /** Indica se o sprite deve ser desenhado espelhado para a esquerda. */
    bool facingLeft() const { return facingLeft_; }
    /** Frame atual do sprite sheet do jogador. */
    int frame() const { return frame_; }
    /** Linha visual interpolada usada para desenhar movimento suave. */
    float renderRow() const;
    /** Coluna visual interpolada usada para desenhar movimento suave. */
    float renderCol() const;

private:
    int row_ = 0;
    int col_ = 0;
    int targetRow_ = 0;
    int targetCol_ = 0;
    bool moving_ = false;
    bool facingLeft_ = false;
    float progress_ = 0.0f;
    float animTime_ = 0.0f;
    int frame_ = 0;
};
