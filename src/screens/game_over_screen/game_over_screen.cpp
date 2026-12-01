// DivineMage - Shooter/src/screens/game_over_screen/game_over_screen.cpp
#include "screens/game_over_screen/game_over_screen.hpp" // Inclui o cabeçalho da classe GameOverScreen
#include "core/config/config.hpp" // Inclui as constantes do jogo (tamanho da tela)

// Constantes e funções auxiliares que só este arquivo usa (o namespace sem nome as esconde do resto do projeto)
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo

    constexpr float BUTTON_WIDTH = 360.0f;  // Largura de cada botão (pixels)
    constexpr float BUTTON_HEIGHT = 64.0f;  // Altura de cada botão (pixels)
    constexpr float BUTTON_SPACING = 24.0f; // Espaço vertical entre os botões

    // Desenha um botão: o fundo clareia quando o mouse está em cima
    void drawButton(const Rectangle &rect, const char *label)  // Função auxiliar drawButton: recebe a área do botão e o texto que aparece nele
    {
        bool hover = CheckCollisionPointRec(GetMousePosition(), rect); // O mouse está em cima do botão?

        DrawRectangleRec(rect, hover ? Color{ 120, 60, 200, 255 } : Color{ 60, 30, 110, 255 });  // Desenha o fundo do botão: mais claro se o mouse está em cima (hover), senão mais escuro
        DrawRectangleLinesEx(rect, 3.0f, hover ? WHITE : Color{ 180, 150, 255, 255 });  // Desenha a borda do botão: branca se o mouse está em cima, senão roxa clara

        int fontSize = 28;  // Tamanho da fonte do texto do botão
        int textWidth = MeasureText(label, fontSize); // Largura do texto, para centralizar
        DrawText(label, (int)(rect.x + (rect.width - textWidth) / 2.0f), (int)(rect.y + (rect.height - fontSize) / 2.0f), fontSize, WHITE);  // Desenha o texto centralizado no botão
    }
}

// Construtor: calcula a posição dos 2 botões, centralizados na tela
GameOverScreen::GameOverScreen() :  // Definição do construtor do GameOverScreen
    _retryButton{ (Config::SCREEN_WIDTH - BUTTON_WIDTH) / 2.0f, 340.0f, BUTTON_WIDTH, BUTTON_HEIGHT },  // Botão Tentar de novo: centralizado na largura da tela, com y = 340
    _menuButton{  (Config::SCREEN_WIDTH - BUTTON_WIDTH) / 2.0f, 340.0f + (BUTTON_HEIGHT + BUTTON_SPACING), BUTTON_WIDTH, BUTTON_HEIGHT }  // Botão Menu principal: um botão (altura + espaçamento) abaixo do primeiro

{
    // Nada a fazer aqui: tudo já foi inicializado na lista acima
    _music.load(ASSETS_PATH "audio/music/game_over.mp3");  // Carrega a música da tela de game over (se o arquivo não existir, o jogo continua sem som)
    _music.setVolume(0.5f);  // Define o volume em 50%
    _music.play();  // Começa a tocar a música
}

// Devolve para onde o jogo deve ir (NONE = continuar nesta tela)
ScreenType GameOverScreen::update(float)  // Definição do método update (o parâmetro dt não tem nome porque esta tela não o usa)
{
    _music.update();  // Alimenta o stream de música (precisa rodar todo frame, senão o som engasga)
    if (IsKeyPressed(KEY_ENTER)) // Atalho: ENTER tenta de novo
    {
        return ScreenType::GAMEPLAY;  // Devolve GAMEPLAY: o Game cria uma nova partida
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))  // Se o botão esquerdo do mouse acabou de ser clicado...
    {
        Vector2 mouse = GetMousePosition();  // Guarda a posição do mouse neste instante

        if (CheckCollisionPointRec(mouse, _retryButton))  // Se o mouse está dentro do botão Tentar de novo...
        {
            return ScreenType::GAMEPLAY; // O Game cria uma GameScreen nova, então o jogo recomeça do zero
        }
        if (CheckCollisionPointRec(mouse, _menuButton))  // Se o mouse está dentro do botão Menu principal...
        {
            return ScreenType::MAIN_MENU;  // Devolve MAIN_MENU: volta ao menu
        }
    }

    return ScreenType::NONE;  // Nenhum botão foi clicado: devolve NONE (continua nesta tela)
}

// Desenha a tela de game over
void GameOverScreen::draw()  // Definição do método draw
{
    ClearBackground(Color{ 25, 5, 10, 255 }); // Fundo vermelho bem escuro

    const char *title = "GAME OVER";  // Texto do título
    int titleSize = 96;  // Tamanho da fonte do título
    DrawText(title, (Config::SCREEN_WIDTH - MeasureText(title, titleSize)) / 2, 140, titleSize, Color{ 220, 40, 50, 255 });  // Desenha o título centralizado, em vermelho

    const char *subtitle = "Voce foi derrotado...";  // Texto do subtítulo
    int subtitleSize = 28;  // Tamanho da fonte do subtítulo
    DrawText(subtitle, (Config::SCREEN_WIDTH - MeasureText(subtitle, subtitleSize)) / 2, 260, subtitleSize, LIGHTGRAY);  // Desenha o subtítulo centralizado

    drawButton(_retryButton, "TENTAR DE NOVO");  // Desenha o botão Tentar de novo
    drawButton(_menuButton, "MENU PRINCIPAL");  // Desenha o botão Menu principal
}
