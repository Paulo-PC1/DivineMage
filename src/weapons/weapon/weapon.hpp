// DivineMage - Shooter/src/weapons/weapon/weapon.hpp
#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação

#include "raylib.h" // Inclui a biblioteca Raylib para manipulação de gráficos e entrada
#include "weapons/projectile/projectile.hpp" // Inclui a definição da classe Projectile
#include <vector> // Inclui a biblioteca padrão de vetores do C++

class Weapon {  // Declara a classe Weapon, uma classe abstrata (tem um método virtual puro), base de todas as armas

public:  // Membros públicos: qualquer código que use a classe pode acessá-los

    //Construtor da classe Weapon
    explicit Weapon(float cooldown);  // Declara o construtor: recebe o tempo de recarga da arma (explicit: impede conversões automáticas)
    
    // Destrutor virtual padrão
    virtual ~Weapon() = default;  // Destrutor virtual padrão: apagar uma arma pela classe base chama o destrutor da classe filha
    
    
    void update(float dt); // Atualiza o estado da arma, incluindo o cooldown e a atualização dos projéteis
    bool canShoot() const; // Verifica se a arma pode atirar (se o cooldown terminou)
    
    virtual bool shoot(Vector2 origin, Vector2 direction, std::vector<Projectile> &projectiles) = 0; // Método virtual puro para atirar, deve ser implementado pelas subclasses

protected:  // Membros protegidos: só a própria classe e suas classes filhas podem acessá-los
    
    void startCooldown(); // Inicia o cooldown da arma

    float _cooldown; // Tempo de recarga da arma
    float _cooldownTimer; // Tempo desde o último disparo    
};
