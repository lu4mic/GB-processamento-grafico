#include "Player.hpp"

#include <algorithm>

/** Reinicia o jogador em um tile especifico, normalmente a posicao lida do TXT. */
void Player::reset(int row, int col)
{
    row_ = row;
    col_ = col;
    targetRow_ = row;
    targetCol_ = col;
    moving_ = false;
    facingLeft_ = false;
    progress_ = 0.0f;
    animTime_ = 0.0f;
    frame_ = 0;
}

/** Define o tile destino e prepara a interpolacao visual entre origem e destino. */
void Player::startMove(int dRow, int dCol)
{
    if (moving_) {
        return;
    }
    targetRow_ = row_ + dRow;
    targetCol_ = col_ + dCol;
    moving_ = true;
    progress_ = 0.0f;
    if (dCol < 0 || (dCol == 0 && dRow < 0)) {
        facingLeft_ = true;
    } else if (dCol > 0 || dRow > 0) {
        facingLeft_ = false;
    }
}

/** Avanca o movimento com base no tempo e escolhe o frame animado enquanto anda. */
void Player::update(float dt)
{
    if (!moving_) {
        frame_ = 0;
        return;
    }

    constexpr float MoveDuration = 0.18f;
    progress_ = std::min(1.0f, progress_ + dt / MoveDuration);
    animTime_ += dt;
    frame_ = 1 + (static_cast<int>(animTime_ * 12.0f) % 3);

    if (progress_ >= 1.0f) {
        row_ = targetRow_;
        col_ = targetCol_;
        moving_ = false;
        progress_ = 0.0f;
    }
}

/** Calcula a linha visual interpolada, diferente da linha logica durante movimento. */
float Player::renderRow() const
{
    if (!moving_) {
        return static_cast<float>(row_);
    }
    return static_cast<float>(row_) + static_cast<float>(targetRow_ - row_) * progress_;
}

/** Calcula a coluna visual interpolada, diferente da coluna logica durante movimento. */
float Player::renderCol() const
{
    if (!moving_) {
        return static_cast<float>(col_);
    }
    return static_cast<float>(col_) + static_cast<float>(targetCol_ - col_) * progress_;
}
