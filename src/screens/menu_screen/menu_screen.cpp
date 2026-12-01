// DivineMage - Shooter/src/screens/menu_screen/menu_screen.cpp
#include "screens/menu_screen/menu_screen.hpp" // Inclui o cabeçalho da classe MenuScreen
#include "core/config/config.hpp" // Inclui as constantes do jogo (tamanho da tela)

// Constantes e funções auxiliares que só este arquivo usa (o namespace sem nome as esconde do resto do projeto)
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo

    constexpr float BUTTON_WIDTH = 320.0f;  // Largura de cada botão (pixels)
    constexpr float BUTTON_HEIGHT = 64.0f;  // Altura de cada botão (pixels)
    constexpr float BUTTON_SPACING = 24.0f; // Espaço vertical entre os botões

    // Desenha um botão: o fundo clareia quando o mouse está em cima
    void drawButton(const Rectangle &rect, const char *label)  // Função auxiliar drawButton: recebe a área do botão e o texto que aparece nele
    {
        bool hover = CheckCollisionPointRec(GetMousePosition(), rect); // O mouse está em cima do botão?

        DrawRectangleRec(rect, hover ? Color{ 120, 60, 200, 255 } : Color{ 60, 30, 110, 255 });  // Desenha o fundo do botão: uma cor mais clara se o mouse está em cima (hover), senão uma mais escura (operador ternário: condição ? valor se verdadeiro : valor se falso)
        DrawRectangleLinesEx(rect, 3.0f, hover ? WHITE : Color{ 180, 150, 255, 255 });  // Desenha a borda do botão: branca se o mouse está em cima, senão roxa clara

        int fontSize = 28;  // Tamanho da fonte do texto do botão
        int textWidth = MeasureText(label, fontSize); // Largura do texto, para centralizar
        DrawText(label, (int)(rect.x + (rect.width - textWidth) / 2.0f), (int)(rect.y + (rect.height - fontSize) / 2.0f), fontSize, WHITE);  // Desenha o texto centralizado no botão (x e y calculados a partir do tamanho do botão e do texto)
    }
}

// Construtor: calcula a posição dos 3 botões, centralizados na tela, um embaixo do outro
MenuScreen::MenuScreen() :  // Definição do construtor do MenuScreen
    _playButton{    (Config::SCREEN_WIDTH - BUTTON_WIDTH) / 2.0f, 320.0f, BUTTON_WIDTH, BUTTON_HEIGHT },  // Botão Jogar: x centraliza o botão na largura da tela, y = 320, com a largura e a altura definidas acima
    _creditsButton{ (Config::SCREEN_WIDTH - BUTTON_WIDTH) / 2.0f, 320.0f + (BUTTON_HEIGHT + BUTTON_SPACING), BUTTON_WIDTH, BUTTON_HEIGHT },  // Botão Créditos: um botão (altura + espaçamento) abaixo do botão Jogar
    _exitButton{    (Config::SCREEN_WIDTH - BUTTON_WIDTH) / 2.0f, 320.0f + 2.0f * (BUTTON_HEIGHT + BUTTON_SPACING), BUTTON_WIDTH, BUTTON_HEIGHT }  // Botão Sair: dois botões (altura + espaçamento) abaixo do botão Jogar

{
    // Nada a fazer aqui: tudo já foi inicializado na lista acima
    _music.load(ASSETS_PATH "audio/music/menu.mp3");  // Carrega a música do menu (se o arquivo não existir, o jogo continua sem som)
    _music.setVolume(0.5f);  // Define o volume em 50%
    _music.play();  // Começa a tocar a música
}

// Devolve para onde o jogo deve ir (NONE = continuar no menu)
ScreenType MenuScreen::update(float)  // Definição do método update (o parâmetro dt não tem nome porque o menu não o usa)
{
    _music.update();  // Alimenta o stream de música (precisa rodar todo frame, senão o som engasga)
    if (IsKeyPressed(KEY_ENTER)) // Atalho: ENTER também inicia o jogo
    {
        return ScreenType::GAMEPLAY;  // Devolve GAMEPLAY: o Game troca para a tela de jogo
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) // Só reage ao momento do clique (e não ao botão segurado)
    {
        Vector2 mouse = GetMousePosition();  // Guarda a posição do mouse neste instante

        if (CheckCollisionPointRec(mouse, _playButton))  // Se o mouse está dentro do botão Jogar...
        {
            return ScreenType::GAMEPLAY;  // Devolve GAMEPLAY: inicia o jogo
        }
        if (CheckCollisionPointRec(mouse, _creditsButton))  // Se o mouse está dentro do botão Créditos...
        {
            return ScreenType::CREDITS;  // Devolve CREDITS: vai para a tela de créditos
        }
        if (CheckCollisionPointRec(mouse, _exitButton))  // Se o mouse está dentro do botão Sair...
        {
            return ScreenType::EXIT;  // Devolve EXIT: o Game fecha o jogo
        }
    }

    return ScreenType::NONE;  // Nenhum botão foi clicado: devolve NONE (continua no menu)
}

// Desenha o menu
void MenuScreen::draw()  // Definição do método draw
{
    ClearBackground(Color{ 20, 10, 35, 255 }); // Fundo roxo bem escuro

    // Título centralizado
    const char *title = "DIVINE MAGE";  // Texto do título
    int titleSize = 80;  // Tamanho da fonte do título
    DrawText(title, (Config::SCREEN_WIDTH - MeasureText(title, titleSize)) / 2, 130, titleSize, Color{ 255, 170, 50, 255 });  // Desenha o título centralizado: x = (largura da tela - largura do texto) / 2

    const char *subtitle = "Um jogo de tiro e magia";  // Texto do subtítulo
    int subtitleSize = 24;  // Tamanho da fonte do subtítulo
    DrawText(subtitle, (Config::SCREEN_WIDTH - MeasureText(subtitle, subtitleSize)) / 2, 225, subtitleSize, Color{ 200, 180, 255, 255 });  // Desenha o subtítulo centralizado

    drawButton(_playButton, "JOGAR");  // Desenha o botão Jogar
    drawButton(_creditsButton, "CREDITOS");  // Desenha o botão Créditos
    drawButton(_exitButton, "SAIR");  // Desenha o botão Sair

    // Dica de controles no rodapé
    const char *hint = "WASD: mover   |   Mouse: mirar e atirar";  // Texto da dica de controles
    int hintSize = 20;  // Tamanho da fonte da dica
    DrawText(hint, (Config::SCREEN_WIDTH - MeasureText(hint, hintSize)) / 2, Config::SCREEN_HEIGHT - 50, hintSize, GRAY);  // Desenha a dica centralizada, perto do rodapé da tela
}
