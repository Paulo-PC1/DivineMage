#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "screens/screen/screen.hpp"  // Inclui a classe Screen, que é a base do MenuScreen
#include "core/audio/music_player.hpp"  // Inclui a classe MusicPlayer, para tocar a música do menu
#include "raylib.h"  // Inclui a biblioteca Raylib (Rectangle)

class MenuScreen : public Screen {  // Declara a classe MenuScreen, que herda de Screen (o menu É uma tela)
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    MenuScreen();  // Declara o construtor padrão do menu

    ScreenType update(float dt) override;  // clique em Jogar/Créditos/Sair devolve o destino
    void draw() override;  // Declara o draw (override: sobrescreve o método virtual puro da classe Screen)

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    Rectangle _playButton;      // áreas clicáveis (CheckCollisionPointRec com o mouse)
    Rectangle _creditsButton;  // Área clicável do botão Créditos
    Rectangle _exitButton;  // Área clicável do botão Sair
    MusicPlayer _music;  // Música de fundo do menu
};