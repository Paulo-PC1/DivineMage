// DivineMage - Shooter/src/weapons/projectile/projectile.cpp
#include "weapons/projectile/projectile.hpp" // Inclusão do cabeçalho da classe
#include "raymath.h" // Inclui a biblioteca Raymath para operações matemáticas, como normalização de vetores
#include <cmath> // sinf e cosf (usados nos efeitos da bola de fogo)

// Funções auxiliares que só este arquivo usa (o namespace sem nome as esconde do resto do projeto)
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo

    // Mistura duas cores: t = 0 devolve a cor "a", t = 1 devolve a cor "b", valores no meio dão cores intermediárias
    Color mixColor(Color a, Color b, float t)  // Função auxiliar mixColor: recebe duas cores e um fator t (de 0 a 1) e devolve a mistura
    {
        return Color{  // Devolve uma nova cor montada com os 4 valores abaixo (vermelho, verde, azul e opacidade)
            (unsigned char)(a.r + (b.r - a.r) * t), // Mistura o canal vermelho
            (unsigned char)(a.g + (b.g - a.g) * t), // Mistura o canal verde
            (unsigned char)(a.b + (b.b - a.b) * t), // Mistura o canal azul
            255                                     // Totalmente opaca (a transparência é aplicada depois com Fade)
        };
    }
}

Projectile::Projectile(Vector2 center, Vector2 direction, float speed, int damage, float lifetime, float radius, Color color)  // Definição do construtor do Projectile: centro, direção, velocidade, dano, tempo de vida, raio e cor
    : Entity(center.x - radius, center.y - radius, 0, 0, radius * 2, radius * 2), // Converte o centro recebido no canto superior esquerdo do hitbox
    _direction(Vector2Normalize(direction)), // Normaliza a direção (comprimento 1)
    _speed(speed),  // Guarda a velocidade
    _damage(damage),  // Guarda o dano
    _lifetimeLeft(lifetime),  // Guarda o tempo de vida, que vai diminuindo a cada frame
    _radius(radius),  // Guarda o raio
    _color(color),  // Guarda a cor base
    _alive(true)  // O projétil nasce vivo
{
    
}

void Projectile::update(float dt, const std::vector<Rectangle> &walls) {  // Definição do método update: recebe o tempo do frame e as paredes
    if (!_alive) return; // Projétil morto não se atualiza

    // Atualiza a posição do projétil
    _x += _direction.x * _speed * dt;  // Move o projétil em x: direção * velocidade * tempo do frame
    _y += _direction.y * _speed * dt;  // Move o projétil em y: direção * velocidade * tempo do frame

    // Atualiza o tempo de vida restante
    _lifetimeLeft -= dt;  // Desconta o tempo do frame do tempo de vida restante
    if (_lifetimeLeft <= 0) {  // Se o tempo de vida acabou...
        _alive = false; // O projétil morre quando o tempo de vida acaba
        return;  // Sai do método (o projétil já morreu, não precisa testar as paredes)
    }

    // Verifica colisão com paredes
    Rectangle hitbox = getHitbox(); // Pega o hitbox uma vez, na posição já atualizada
    for (const Rectangle &wall : walls) {  // Para cada parede da lista...
        if (CheckCollisionRecs(hitbox, wall)) {  // Se o hitbox do projétil se sobrepõe a esta parede...
            _alive = false; // O projétil morre ao colidir com uma parede
            return;  // Sai do método (já morreu, não precisa testar as outras paredes)
        }
    }
}

// Desenha uma bola de fogo. Tudo é feito com círculos sobrepostos, em 4 camadas (de trás para frente)
void Projectile::draw() const {  // Definição do método draw
    if(!_alive)  // Se o projétil está morto...
    {
        return; // Projétil morto não é desenhado
    }

    Vector2 center = getCenter(); // O desenho é centrado no hitbox, que é onde a colisão acontece

    // Tremular: o tamanho oscila um pouco com o passar do tempo (usa o tempo de vida restante, que diminui sozinho)
    float flicker = 1.0f + 0.15f * sinf(_lifetimeLeft * 40.0f);  // Calcula o fator de tremular: o seno do tempo vai de -1 a 1, então o resultado fica entre 0,85 e 1,15

    // Camada 1: a cauda de fogo. Círculos atrás da bola (direção contrária ao movimento), cada vez menores e mais transparentes
    Color tailColor = mixColor(_color, RED, 0.6f); // A cauda é mais avermelhada que a bola
    for (int i = 5; i >= 1; --i) // De trás para frente, para os círculos próximos ficarem por cima
    {
        float distance = _radius * 0.9f * i; // Quanto mais longe da bola, maior o i
        Vector2 tailPos = { center.x - _direction.x * distance, center.y - _direction.y * distance };  // Posição deste círculo da cauda: o centro menos a direção multiplicada pela distância (volta para trás da bola)
        float tailRadius = _radius * (1.0f - 0.15f * i); // Fica menor com a distância
        float tailAlpha = 0.55f - 0.09f * i;             // Fica mais transparente com a distância
        DrawCircleV(tailPos, tailRadius, Fade(tailColor, tailAlpha));  // Desenha o círculo da cauda com a transparência calculada (Fade aplica a opacidade à cor)
    }

    // Camada 2: o brilho. O modo aditivo SOMA as cores com o fundo, o que cria o efeito de luz
    BeginBlendMode(BLEND_ADDITIVE);  // Liga o modo aditivo (as cores se somam ao fundo, como uma luz)
        DrawCircleV(center, _radius * 2.4f * flicker, Fade(_color, 0.18f)); // Halo externo (bem fraco)
        DrawCircleV(center, _radius * 1.7f * flicker, Fade(_color, 0.30f)); // Halo interno
    EndBlendMode();  // Volta ao modo de mistura normal

    // Camada 3: o corpo da bola, em três círculos, cada um mais claro e menor que o anterior
    DrawCircleV(center, _radius * 1.15f * flicker, _color);                           // Chama externa (cor base)
    DrawCircleV(center, _radius * 0.80f * flicker, mixColor(_color, YELLOW, 0.75f));  // Chama do meio (amarelada)
    DrawCircleV(center, _radius * 0.40f, mixColor(_color, WHITE, 0.90f));             // Núcleo quase branco

    // Camada 4: duas faíscas girando em volta da bola
    float t = _lifetimeLeft; // Qualquer valor que mude com o tempo serve para movimentar as faíscas
    Vector2 spark1 = { center.x + cosf(t * 17.0f) * _radius * 1.8f,        center.y + sinf(t * 17.0f) * _radius * 1.8f };  // Posição da primeira faísca: gira em volta do centro (cosseno em x e seno em y formam um círculo)
    Vector2 spark2 = { center.x + cosf(t * 23.0f + 2.0f) * _radius * 2.2f, center.y + sinf(t * 23.0f + 2.0f) * _radius * 2.2f };  // Posição da segunda faísca: gira mais rápido, com raio maior e um ângulo inicial diferente
    DrawCircleV(spark1, 1.0f, YELLOW);  // Desenha a primeira faísca: um ponto amarelo de 1 pixel de raio
    DrawCircleV(spark2, 1.0f, mixColor(_color, YELLOW, 0.5f));  // Desenha a segunda faísca, numa cor entre a base e o amarelo
}

bool Projectile::isAlive() const {  // Definição do getter isAlive
    return _alive;  // Devolve se o projétil está vivo
}

void Projectile::destroy(){  // Definição do método destroy
    _alive = false;  // Marca o projétil como morto
}

int Projectile::getDamage() const {  // Definição do getter getDamage
    return _damage;  // Devolve o dano do projétil
}
