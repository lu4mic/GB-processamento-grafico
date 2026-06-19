# Ilha Isometrica

Trabalho desenvolvido para a disciplina de Processamento Grafico/Computacao Grafica.

## Integrantes do Grupo

* Luiza Michel

## Como compilar

Este programa foi feito em C++17 com GLFW, OpenGL e GLM. No Linux, dentro desta pasta:

```bash
cmake -S . -B build
cmake --build build
```

O CMake procura GLFW/OpenGL/GLM instalados no sistema. Nesta codebase nao havia CMake raiz para integrar, entao o trabalho possui um `CMakeLists.txt` proprio.

## Como executar

Depois de compilar:

```bash
./build/gb_tilemap_isometrico
```

Controles:

* `W` ou seta para cima: norte
* `S` ou seta para baixo: sul
* `D` ou seta para direita: leste
* `A` ou seta para esquerda: oeste
* `E`: nordeste
* `Q`: noroeste
* `C`: sudeste
* `Z`: sudoeste
* combinacoes `W+A`, `W+D`, `S+A`, `S+D` tambem geram diagonais
* `R`: reinicia depois de vitoria ou derrota
* `ESC`: fecha a janela

## Sobre o Programa

`Ilha Isometrica` e um prototipo minimalista de jogo em tilemap isometrico do tipo diamond. O jogador caminha de centro em centro de tile, coleta cristais, evita lava, nao atravessa agua ou rochas, ativa um tile especial que muda de tipo e vence ao coletar todos os cristais e chegar ao portal.

O projeto cria texturas pixel-art proceduralmente em C++ para evitar dependencia de assets externos e para deixar claro que o visual foi produzido para este trabalho. Mesmo assim, o desenho usa atlas de textura, coordenadas UV, shader e sprite sheet animado.

## Formato do arquivo de configuracao

O mapa fica em `config/map.txt`. Linhas iniciadas com `#` sao comentarios.

Comandos principais:

```txt
size <linhas> <colunas>
tile_size <largura> <altura>
tile <id> <nome> <indice_atlas> <flags...>
player <linha> <coluna>
goal <linha> <coluna>
item <tipo> <linha> <coluna>
object <tipo> <linha> <coluna>
map
... matriz de ids ...
endmap
```

Flags de tile:

* `walkable`: o jogador pode pisar.
* `blocked`: o jogador nao pode pisar.
* `danger`: causa derrota quando o jogador pisa.
* `goal`: representa tile de objetivo.
* `swap=<id>`: troca o tile atual para outro id quando o jogador pisa nele.

Exemplo usado no trabalho:

```txt
tile 2 lava 2 walkable danger
tile 3 rune 3 walkable swap=4
tile 6 portal 6 walkable goal
```

A matriz final possui 15x15 tiles e usa os ids definidos anteriormente.

## Principais decisoes de projeto

O projeto foi separado em classes pequenas: `TileMap` carrega e valida o TXT, `Player` controla movimento centro-a-centro e animacao, `Game` coordena regras, input e desenho, `Renderer` desenha quads texturizados com VBO, `Shader` compila shaders e `Texture` gera os atlas procedurais.

A conversao isometrica usada e:

```txt
x = origemX + (coluna - linha) * tileWidth / 2
y = origemY + (coluna + linha) * tileHeight / 2
```

Essa formula separa a logica em linha/coluna da posicao final em tela. Assim o bloqueio de tiles, coleta, lava, troca de tile e vitoria funcionam sobre a matriz do mapa, enquanto o desenho apenas converte cada celula para coordenadas isometricas.

As texturas sao geradas em memoria para reduzir risco de plagio e eliminar creditos externos. A cor magenta pura e tratada como transparente no fragment shader.

## Requisitos implementados

* Mapa 15x15 carregado de arquivo TXT.
* Formato de configuracao com dimensoes, tiles, matriz, jogador, itens, objetivo e objetos.
* Tiles caminhaveis, bloqueados, perigosos, trocaveis e de objetivo definidos no TXT.
* Personagem como sprite animado em sprite sheet de 4 frames.
* Controle por teclado em 8 direcoes.
* Movimento de centro para centro de tile.
* Bloqueio de agua e rochas.
* Coleta de cristais.
* Lava como tile perigoso com derrota.
* Tile `rune` troca para `flower` ao ser pisado.
* Vitoria ao coletar todos os cristais e chegar ao portal.
* Objetos decorativos posicionados pelo TXT.
* README e roteiro de apresentacao.

## Observacoes

O codigo nao altera os trabalhos antigos do repositorio. Como os exercicios anteriores estavam em Python com GLFW/PyOpenGL e nao havia CMake raiz, este trabalho usa C++ com CMake proprio dentro da pasta `GB_TILEMAP_ISOMETRICO`.

Em ambientes sem display grafico, o programa pode falhar ao inicializar GLFW. Em um desktop com OpenGL disponivel, a janela deve abrir normalmente.

## Creditos

Assets visuais: gerados proceduralmente no proprio codigo C++ do trabalho.

## Referencias

* Template simples de README: https://github.com/fellowsheep/PGCCHIB/blob/main/README_TEMPLATE_SIMPLES.md
* Rocha, E. J. T. S. (2003). Conceitos teoricos dos jogos isometricos. In Forge 16V: Um framework para desenvolvimento de jogos isometricos, Cap. 4, pp. 51-68.
* Primer conceitual de mundos isometricos: https://gamedevelopment.tutsplus.com/creating-isometric-worlds-primer-for-game-developers-updated--cms-28392t
* Continuidade do primer: https://gamedevelopment.tutsplus.com/updated-primer-for-creating-isometric-worlds-continued--cms-28503t
