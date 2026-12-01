#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "screens/screen/screen.hpp"  // Inclui a classe Screen, que é a base do CreditsScreen
#include "core/audio/music_player.hpp"  // Inclui a classe MusicPlayer, para tocar a música dos créditos
#include "raylib.h"  // Inclui a biblioteca Raylib (Rectangle)

class CreditsScreen : public Screen {  // Declara a classe CreditsScreen, que herda de Screen
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    CreditsScreen();  // Declara o construtor padrão

    ScreenType update(float dt) override;  // botão Voltar ou ESC → MAIN_MENU
    void draw() override;  // Declara o draw (override: sobrescreve o método virtual puro da classe Screen)

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    Rectangle _backButton;  // Área clicável do botão Voltar
    MusicPlayer _music;  // Música de fundo dos créditos
};