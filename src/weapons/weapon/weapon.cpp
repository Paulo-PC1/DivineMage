// DivineMage - Shooter/src/weapons/weapon/weapon.cpp
#include "weapons/weapon/weapon.hpp" // Inclui cabeçalho da classe

Weapon::Weapon(float cooldown) : _cooldown(cooldown), _cooldownTimer(0.0f)  // Definição do construtor do Weapon: guarda o cooldown e começa com o contador em zero (a arma pode atirar de cara)
{
    
}

void Weapon::update(float dt)  // Definição do método update: recebe o tempo do frame
{
    if (_cooldownTimer > 0.0f)  // Se o contador ainda está rodando (maior que zero)...
    {
        _cooldownTimer -= dt;  // Desconta o tempo do frame do contador
        if (_cooldownTimer < 0.0f)  // Se o contador ficou negativo...
        {
            _cooldownTimer = 0.0f; // Garante que o temporizador não fique negativo
        }
    }
}

bool Weapon::canShoot() const  // Definição do método canShoot
{
    return _cooldownTimer <= 0.0f; // Retorna true se o temporizador de cooldown for menor ou igual a zero, indicando que a arma pode atirar
}

void Weapon::startCooldown()  // Definição do método startCooldown
{
    _cooldownTimer = _cooldown; // Reinicia o temporizador de cooldown com o valor do cooldown da arma
}