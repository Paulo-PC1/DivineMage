#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "potions/potion/potion.hpp"  // Inclui a classe Potion, que é a base da HealthPotion

class HealthPotion : public Potion {  // Declara a classe HealthPotion, que herda de Potion
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    explicit HealthPotion(int healAmount = 30);  // Declara o construtor: quanto a poção cura (explicit: impede conversão automática; 30 é o valor padrão)

    bool canApply(const Actor &target) const override;  // só se a vida não estiver cheia
    void apply(Actor &target) const override;           // target.heal(_healAmount)

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    int _healAmount;  // Quanto de vida a poção devolve
};