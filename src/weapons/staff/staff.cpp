// DivineMage - Shooter/src/weapons/staff/staff.cpp
#include "weapons/staff/staff.hpp" // Inclui cabeçalho da classe

// Constantes que só este arquivo usa (o namespace sem nome as esconde do resto do projeto)
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo
    constexpr float COOLDOWN = 0.75f;            // Segundos entre um tiro e outro
    constexpr float PROJECTILE_SPEED = 260.0f;   // Velocidade do projétil (pixels por segundo)
    constexpr int   DAMAGE = 10;                 // Dano de cada projétil
    constexpr float PROJECTILE_LIFETIME = 1.2f;  // Segundos até o projétil sumir sozinho
    constexpr float PROJECTILE_RADIUS = 5.0f;    // Raio do projétil (define também o tamanho do hitbox)
}

// Construtor: a BASE (Weapon) vem primeiro na lista de inicialização
Staff::Staff() :  // Definição do construtor do Staff
    Weapon(COOLDOWN), // Informa o cooldown ao construtor da classe base
    _projectileSpeed(PROJECTILE_SPEED),  // Guarda a velocidade dos projéteis
    _damage(DAMAGE),  // Guarda o dano dos projéteis
    _projectileLifetime(PROJECTILE_LIFETIME)  // Guarda o tempo de vida dos projéteis
{
    // Nada a fazer aqui: tudo já foi inicializado na lista acima
}

// Tenta atirar: devolve true se o tiro saiu, false se a arma ainda está em cooldown
bool Staff::shoot(Vector2 origin, Vector2 direction, std::vector<Projectile> &projectiles)  // Definição do método shoot: origem do tiro, direção e a lista onde o projétil é adicionado
{
    if (!canShoot()) // Método da classe base: o contador do cooldown já zerou?
    {
        return false; // Ainda em cooldown, não atira
    }

    // Cria o projétil direto dentro do vetor (origin é o CENTRO do projétil). ORANGE é a cor base da bola de fogo
    projectiles.emplace_back(origin, direction, _projectileSpeed, _damage, _projectileLifetime, PROJECTILE_RADIUS, ORANGE);  // emplace_back cria o Projectile direto dentro da lista, com os argumentos: origem, direção, velocidade, dano, tempo de vida, raio e cor

    startCooldown(); // Método da classe base: reinicia o contador do cooldown

    return true; // O tiro saiu
}
