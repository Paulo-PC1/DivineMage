// DivineMage - Shooter/src/staff/staff/staff.hpp
#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação

#include "weapons/weapon/weapon.hpp" // Inclui a definição da classe Weapon

class Staff : public Weapon {  // Declara a classe Staff (o cajado), que herda de Weapon

public:  // Membros públicos: qualquer código que use a classe pode acessá-los

    //Construtor da classe Staff
    Staff();  // Declara o construtor padrão do cajado (sem parâmetros: os valores ficam no staff.cpp)
    
    bool shoot(Vector2 origin, Vector2 direction, std::vector<Projectile> &projectiles) override; // Implementação do método shoot da classe Weapon
    
private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    
    float _projectileSpeed; // Velocidade do projétil disparado pelo cajado
    int _damage; // Dano do projétil disparado pelo cajado
    float _projectileLifetime; // Tempo de vida do projétil disparado pelo cajado
};