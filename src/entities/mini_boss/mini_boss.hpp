#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "entities/enemy/enemy.hpp"  // Inclui a classe Enemy, que é a base do MiniBoss

class MiniBoss : public Enemy {  // Declara a classe MiniBoss, que herda de Enemy (o chefe É um inimigo)
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    MiniBoss(float x, float y, const Texture2D &texture);  // sprite 64x64, mais vida e hitbox maior

    void update(float dt, const std::vector<Rectangle> &walls) override;  // Enemy::update (perseguir) + conta o cooldown
    void attack(std::vector<Projectile> &projectiles) override;           // rajada radial quando o cooldown zera

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    float _attackCooldown;      // intervalo entre rajadas
    float _attackTimer;         // tempo que falta para a próxima
    int _projectilesPerBurst;   // quantos tiros no anel (ex: 8)
    float _projectileSpeed;  // Velocidade de cada projétil da rajada
    int _projectileDamage;  // Dano de cada projétil da rajada
    float _projectileLifetime;  // Tempo de vida de cada projétil da rajada (segundos)
};