// DivineMage - Shooter/src/screens/credits_screen/credits_screen.cpp
#include "screens/credits_screen/credits_screen.hpp" // Inclui o cabeçalho da classe CreditsScreen
#include "core/config/config.hpp" // Inclui as constantes do jogo (tamanho da tela)

// Constantes e funções auxiliares que só este arquivo usa (o namespace sem nome as esconde do resto do projeto)
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo

    constexpr float BUTTON_WIDTH = 280.0f;  // Largura do botão Voltar (pixels)
    constexpr float BUTTON_HEIGHT = 56.0f;  // Altura do botão Voltar (pixels)

    // Linhas dos créditos.
    constexpr const char *LINES[] = {  // Array de textos (um por linha dos créditos). Cada elemento é um texto entre aspas; o array é constexpr (fixo, resolvido na compilação)
        "Programacao e Design: Paulo Cezar",  // Linha 1 dos créditos
        "Arte (tilesets e jogador): Natalia Daiane, Paulo Cezar",  // Linha 2 dos créditos
        "Inimigos: Tiny RPG Character Asset Pack 02 - by Zerie",  // Linha 3 dos créditos
        "Mini-Boss: Dark Mage -Pixel art - by Pino Games",  // Linha 4 dos créditos
        "Disciplina: Programacao Orientada a Objetos",  // Linha 5 dos créditos
        "Professor: Paulo Giovani",  // Linha 6 dos créditos
        "Musicas: 16-Bit Fantasy & Adventure Music Pack - by xDeviruchi ",  // Linha 7 dos créditos
        "Feito com C++ e raylib",  // Linha 8 dos créditos
    };
    constexpr int LINE_COUNT = sizeof(LINES) / sizeof(LINES[0]); // Quantas linhas existem no array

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

// Construtor: posiciona o botão Voltar, centralizado perto do rodapé
CreditsScreen::CreditsScreen() :  // Definição do construtor do CreditsScreen
    _backButton{ (Config::SCREEN_WIDTH - BUTTON_WIDTH) / 2.0f, Config::SCREEN_HEIGHT - 120.0f, BUTTON_WIDTH, BUTTON_HEIGHT }  // Botão Voltar: centralizado na largura da tela e a 120 pixels do rodapé

{
    // Nada a fazer aqui: tudo já foi inicializado na lista acima
    _music.load(ASSETS_PATH "audio/music/credits.mp3");  // Carrega a música dos créditos (se o arquivo não existir, o jogo continua sem som)
    _music.setVolume(0.5f);  // Define o volume em 50%
    _music.play();  // Começa a tocar a música
}

// Volta ao menu com o botão, ESC ou ENTER
ScreenType CreditsScreen::update(float)  // Definição do método update (o parâmetro dt não tem nome porque esta tela não o usa)
{
    _music.update();  // Alimenta o stream de música (precisa rodar todo frame, senão o som engasga)
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) // O ESC só funciona porque o Game desliga a tecla de fechar a janela
    {
        return ScreenType::MAIN_MENU;  // Devolve MAIN_MENU: volta ao menu
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), _backButton))  // Se o botão esquerdo do mouse acabou de ser clicado E o mouse está dentro do botão Voltar...
    {
        return ScreenType::MAIN_MENU;  // Devolve MAIN_MENU: volta ao menu
    }

    return ScreenType::NONE;  // Nenhuma ação: devolve NONE (continua nesta tela)
}

// Desenha os créditos
void CreditsScreen::draw()  // Definição do método draw
{
    ClearBackground(Color{ 20, 10, 35, 255 });  // Pinta o fundo de roxo bem escuro (e apaga o frame anterior)

    const char *title = "CREDITOS";  // Texto do título
    int titleSize = 72;  // Tamanho da fonte do título
    DrawText(title, (Config::SCREEN_WIDTH - MeasureText(title, titleSize)) / 2, 80, titleSize, Color{ 255, 170, 50, 255 });  // Desenha o título centralizado

    int lineSize = 28;  // Tamanho da fonte das linhas dos créditos
    int y = 220; // Posição vertical da primeira linha
    for (int i = 0; i < LINE_COUNT; ++i)  // Para cada linha do array (i vai de 0 até LINE_COUNT - 1)...
    {
        DrawText(LINES[i], (Config::SCREEN_WIDTH - MeasureText(LINES[i], lineSize)) / 2, y, lineSize, WHITE);  // Desenha a linha i centralizada, na posição vertical y
        y += 44; // Desce para a próxima linha
    }

    drawButton(_backButton, "VOLTAR");  // Desenha o botão Voltar
}
