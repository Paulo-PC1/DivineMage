// DivineMage - Shooter/src/potions/health_potion/health_potion.cpp
#include "potions/health_potion/health_potion.hpp" // Inclui o cabeçalho da classe HealthPotion
#include "entities/actor/actor.hpp" // Precisa da definição COMPLETA de Actor (o potion.hpp só tem a declaração antecipada)

// Construtor: guarda quanto a poção cura
HealthPotion::HealthPotion(int healAmount) :  // Definição do construtor da HealthPotion: recebe quanto ela cura
    _healAmount(healAmount)  // Guarda o valor de cura
{
    // Nada a fazer aqui: tudo já foi inicializado na lista acima
}

// A regra desta poção: só pode ser usada se a vida NÃO estiver cheia
bool HealthPotion::canApply(const Actor &target) const  // Definição do método canApply: pergunta se a poção pode ser usada neste alvo
{
    return target.getHealth() < target.getMaxHealth();  // Só pode usar se a vida atual do alvo for menor que a vida máxima
}

// O efeito desta poção: cura (o Actor::heal já garante que a vida não passa do máximo)
void HealthPotion::apply(Actor &target) const  // Definição do método apply: aplica o efeito da poção no alvo
{
    target.heal(_healAmount);  // Cura o alvo (o Actor::heal impede a vida de passar do máximo)
}
