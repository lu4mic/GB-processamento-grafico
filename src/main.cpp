#include "Game.hpp"

#include <exception>
#include <iostream>

/** Ponto de entrada: cria o jogo, inicializa recursos e inicia o loop principal. */
int main()
{
    try {
        Game game;
        if (!game.init()) {
            return 1;
        }
        game.run();
    } catch (const std::exception& ex) {
        std::cerr << "Erro: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
