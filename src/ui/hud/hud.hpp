#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "raylib.h"  // Inclui a biblioteca Raylib (Texture2D)

class Player;  // declaração antecipada

// Lê o jogador a cada frame e desenha a vida. Desenhado FORA do BeginMode2D
class Hud {  // Declara a classe Hud, a interface que mostra a vida do jogador
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    Hud();                                  // carrega o ícone do coração (se o PNG existir)

    Hud(const Hud &) = delete;              // copiar duplicaria o id da textura
    Hud &operator=(const Hud &) = delete;  // Desabilita a atribuição por cópia (mesmo motivo do construtor de cópia acima)

    void unload();                          // descarrega a textura (a GameScreen chama, igual ao Player)
    void draw(const Player &player) const;  // ícone de coração + barra de vida

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    Texture2D _heartTexture;  // Textura do coração (id 0 = o arquivo não existe, e o jogo desenha o coração com formas)
};             
