// DivineMage - Shooter/src/ui/hud/hud.cpp
#include "ui/hud/hud.hpp" // Inclui o cabeçalho da classe Hud
#include "entities/player/player.hpp" // Definição completa de Player (precisa de getHealth e getMaxHealth)

// Constantes que só este arquivo usa (o namespace sem nome as esconde do resto do projeto)
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo


    // Enquanto o arquivo não existir, o jogo desenha um coração com formas simples
    constexpr const char *HEART_SPRITE = ASSETS_PATH "sprites/hud/heart1.png";  // Caminho do sprite do coração (ASSETS_PATH vem do CMake e é colado ao texto pelo compilador)

    constexpr float MARGIN = 16.0f;      // Distância da borda da tela
    constexpr float ICON_SIZE = 32.0f;   // Tamanho do ícone do coração, em pixels
    constexpr float BAR_WIDTH = 220.0f;  // Largura da barra de vida
    constexpr float BAR_HEIGHT = 20.0f;  // Altura da barra de vida

    // Desenha um coração com formas simples (dois círculos em cima e um triângulo embaixo)
    void drawHeartShape(Vector2 center, float size, Color color)  // Função auxiliar drawHeartShape: desenha um coração com formas, na posição, tamanho e cor recebidos
    {
        float radius = size * 0.28f;  // Raio dos dois círculos de cima do coração (28% do tamanho)
        DrawCircleV(Vector2{ center.x - size * 0.22f, center.y - size * 0.12f }, radius, color); // Lobo esquerdo
        DrawCircleV(Vector2{ center.x + size * 0.22f, center.y - size * 0.12f }, radius, color); // Lobo direito

        // Ponta de baixo (os vértices precisam estar em sentido anti-horário: esquerda, baixo, direita)
        DrawTriangle(  // Desenha o triângulo da ponta de baixo, com os 3 vértices abaixo e a cor
            Vector2{ center.x - size * 0.48f, center.y - size * 0.02f },  // Vértice da esquerda
            Vector2{ center.x,                center.y + size * 0.48f },  // Vértice de baixo (a ponta do coração)
            Vector2{ center.x + size * 0.48f, center.y - size * 0.02f },  // Vértice da direita
            color);  // Cor do triângulo (o parâmetro color da função)
    }
}

// Construtor: carrega o ícone se o arquivo existir
Hud::Hud() :  // Definição do construtor do Hud
    _heartTexture{} // Começa vazia (id = 0)
{
    if (FileExists(HEART_SPRITE))  // Se o arquivo do coração existe no disco...
    {
        _heartTexture = LoadTexture(HEART_SPRITE);  // Carrega a textura do coração
        SetTextureFilter(_heartTexture, TEXTURE_FILTER_POINT); // Pixels nítidos
    }
}

// Descarrega a textura, se houver
void Hud::unload()  // Definição do método unload
{
    if (_heartTexture.id != 0)  // Só descarrega se existe textura carregada (id diferente de zero)
    {
        UnloadTexture(_heartTexture);  // Libera a textura da memória da placa de vídeo
        _heartTexture = {}; // Zera, para uma segunda chamada não fazer nada
    }
}

// Desenha a vida do jogador no canto superior esquerdo
void Hud::draw(const Player &player) const  // Definição do método draw: recebe o jogador só para leitura (const)
{
    int health = player.getHealth();  // Lê a vida atual do jogador
    int maxHealth = player.getMaxHealth();  // Lê a vida máxima do jogador
    float ratio = (maxHealth > 0) ? (float)health / (float)maxHealth : 0.0f; // Fração da vida, de 0 a 1

    // Ícone do coração
    if (_heartTexture.id != 0)  // Se existe a textura do coração...
    {
        float scale = ICON_SIZE / (float)_heartTexture.width; // Ajusta o sprite para o tamanho do ícone
        DrawTextureEx(_heartTexture, Vector2{ MARGIN, MARGIN }, 0.0f, scale, WHITE);  // Desenha a textura na posição da margem, com a escala calculada (WHITE = cores originais)
    }
    else  // Senão (não há textura)...
    {
        drawHeartShape(Vector2{ MARGIN + ICON_SIZE / 2.0f, MARGIN + ICON_SIZE / 2.0f }, ICON_SIZE, RED); // Placeholder
    }

    // Barra de vida, ao lado do ícone
    Rectangle bar = { MARGIN + ICON_SIZE + 12.0f, MARGIN + (ICON_SIZE - BAR_HEIGHT) / 2.0f, BAR_WIDTH, BAR_HEIGHT };  // Retângulo da barra de vida: fica ao lado do ícone e centralizada verticalmente com ele
    DrawRectangleRec(bar, Fade(BLACK, 0.6f)); // Fundo da barra
    DrawRectangleRec(Rectangle{ bar.x, bar.y, bar.width * ratio, bar.height }, Color{ 200, 40, 50, 255 }); // Parte cheia
    DrawRectangleLinesEx(bar, 2.0f, WHITE); // Borda

    // Texto "vida / vida máxima" centralizado na barra
    const char *text = TextFormat("%d / %d", health, maxHealth);  // Monta o texto "vida / vida máxima" (TextFormat funciona como printf: %d vira um número inteiro)
    int fontSize = 16;  // Tamanho da fonte do texto
    int textWidth = MeasureText(text, fontSize);  // Mede a largura do texto em pixels (para centralizá-lo)
    DrawText(text, (int)(bar.x + (bar.width - textWidth) / 2.0f), (int)(bar.y + (bar.height - fontSize) / 2.0f), fontSize, WHITE);  // Desenha o texto no centro da barra
}
