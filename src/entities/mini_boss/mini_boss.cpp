// DivineMage - Shooter/src/entities/mini_boss/mini_boss.cpp
#include "entities/mini_boss/mini_boss.hpp" // Inclui o cabeçalho da classe MiniBoss
#include <cmath> // cosf e sinf

// Constantes do chefe (o namespace sem nome as esconde do resto do projeto)
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo
    constexpr int   FRAMES = 4;            //  número de frames do sprite Boss_Walk.png

    // Hitbox relativo ao canto superior esquerdo do sprite do chefe (64x64)
    constexpr float HITBOX_OFFSET_X = 16.0f;  // Deslocamento x do hitbox em relação ao canto do sprite (pixels)
    constexpr float HITBOX_OFFSET_Y = 24.0f;  // Deslocamento y do hitbox em relação ao canto do sprite (pixels)
    constexpr float HITBOX_WIDTH    = 32.0f;  // Largura do hitbox (pixels)
    constexpr float HITBOX_HEIGHT   = 36.0f;  // Altura do hitbox (pixels)

    constexpr float SPEED = 40.0f;          // Mais lento que o inimigo comum, mas mais perigoso
    constexpr int   MAX_HEALTH = 150;       // 15 tiros do cajado
    constexpr int   CONTACT_DAMAGE = 20;    // Dano ao encostar

    // O ataque: uma rajada de projéteis em anel (todas as direções ao mesmo tempo)
    constexpr float ATTACK_COOLDOWN = 1.5f;     // Segundos entre uma rajada e outra
    constexpr int   PROJECTILES_PER_BURST = 8;  // Quantos projéteis em cada rajada
    constexpr float PROJECTILE_SPEED = 140.0f;  // Velocidade de cada projétil
    constexpr int   PROJECTILE_DAMAGE = 15;     // Dano de cada projétil
    constexpr float PROJECTILE_LIFETIME = 3.0f; // Segundos até o projétil sumir
    constexpr float PROJECTILE_RADIUS = 6.0f;   // Raio de cada projétil
}

// Construtor: a BASE (Enemy) vem primeiro, e o chefe informa os valores dele (hitbox, vida, dano, velocidade)
MiniBoss::MiniBoss(float x, float y, const Texture2D &texture) :  // Definição do construtor do MiniBoss: posição e textura
    Enemy(x, y, texture, FRAMES, HITBOX_OFFSET_X, HITBOX_OFFSET_Y, HITBOX_WIDTH, HITBOX_HEIGHT, SPEED, MAX_HEALTH, CONTACT_DAMAGE),  // Chama o construtor protegido do Enemy, passando os valores do chefe (frames, hitbox, velocidade, vida e dano)
    _attackCooldown(ATTACK_COOLDOWN),  // Guarda o intervalo entre as rajadas
    _attackTimer(ATTACK_COOLDOWN), // Começa em cooldown, para não atacar no instante em que o jogador entra na sala
    _projectilesPerBurst(PROJECTILES_PER_BURST),  // Guarda quantos projéteis há em cada rajada
    _projectileSpeed(PROJECTILE_SPEED),  // Guarda a velocidade dos projéteis
    _projectileDamage(PROJECTILE_DAMAGE),  // Guarda o dano dos projéteis
    _projectileLifetime(PROJECTILE_LIFETIME)  // Guarda o tempo de vida dos projéteis
{
    // Nada a fazer aqui: tudo já foi inicializado na lista acima
}

// O chefe persegue como um inimigo comum e, além disso, conta o tempo para o próximo ataque
void MiniBoss::update(float dt, const std::vector<Rectangle> &walls)  // Definição do método update (sobrescreve o do Enemy)
{
    Enemy::update(dt, walls); // Reaproveita a perseguição, a animação e a invulnerabilidade da classe base

    if (_attackTimer > 0.0f) // Se ainda está em cooldown
    {
        _attackTimer -= dt; // Desconta o tempo
    }
}

// Rajada radial: quando o cooldown zera, dispara um anel de projéteis em volta do chefe
void MiniBoss::attack(std::vector<Projectile> &projectiles)  // Definição do método attack (sobrescreve o do Enemy, que não fazia nada)
{
    if (_attackTimer > 0.0f)  // Se o cooldown ainda não zerou...
    {
        return; // Ainda em cooldown, não ataca
    }

    Vector2 origin = getCenter(); // Os projéteis saem do centro do chefe
    float startAngle = (float)GetTime(); // O anel começa girado de forma diferente a cada rajada (o tempo muda sempre)

    for (int i = 0; i < _projectilesPerBurst; ++i)  // Laço que cria um projétil para cada posição do anel (i vai de 0 até o número de projéteis - 1)
    {
        // Divide a volta completa (2 * PI radianos) em partes iguais, uma para cada projétil
        float angle = startAngle + i * (2.0f * PI / _projectilesPerBurst);  // Calcula o ângulo deste projétil: o ângulo inicial mais i fatias iguais da volta completa
        Vector2 direction = { cosf(angle), sinf(angle) }; // Direção de comprimento 1 apontando para esse ângulo

        // Projétil roxo, para ser diferente da bola de fogo laranja do jogador
        projectiles.emplace_back(origin, direction, _projectileSpeed, _projectileDamage,  // Cria o projétil direto dentro da lista: origem, direção, velocidade, dano...
                                 _projectileLifetime, PROJECTILE_RADIUS, Color{ 190, 80, 255, 255 });  // ...tempo de vida, raio e a cor roxa (valores R, G, B e opacidade)
    }

    _attackTimer = _attackCooldown; // Reinicia o cooldown
}
