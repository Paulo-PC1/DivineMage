#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "screens/screen/screen.hpp"  // Inclui a classe Screen, que é a base do GameOverScreen
#include "core/audio/music_player.hpp"  // Inclui a classe MusicPlayer, para tocar a música do game over
#include "raylib.h"  // Inclui a biblioteca Raylib (Rectangle)

class GameOverScreen : public Screen {  // Declara a classe GameOverScreen, que herda de Screen
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    GameOverScreen();  // Declara o construtor padrão

    ScreenType update(float dt) override;  // Tentar de novo → GAMEPLAY, Menu → MAIN_MENU
    void draw() override;  // Declara o draw (override: sobrescreve o método virtual puro da classe Screen)

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    Rectangle _retryButton;  // Área clicável do botão Tentar de novo
    Rectangle _menuButton;  // Área clicável do botão Menu principal
    MusicPlayer _music;  // Música de fundo da tela de game over
};