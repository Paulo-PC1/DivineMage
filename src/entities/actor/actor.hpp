//DivineMage - Shooter/src/entities/actor/actor.hpp
#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação

#include "entities/entity/entity.hpp"  // Inclui a classe Entity, que é a base do Actor

class Actor : public Entity {  // Declara a classe Actor, que herda de Entity (public: mantém a relação "é um")
    
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    
    // Construtor da classe Actor, que herda de Entity e adiciona atributos específicos para atores, como velocidade e saúde máxima
    Actor(float x, float y, float hitboxOffSetX, float hitboxOffSetY, float hitboxWidth, float hitboxHeight, float speed, int maxHealth);  // Declara o construtor do Actor: dados do hitbox, velocidade e vida máxima
    
    void takeDamage(int amount); // Método que ignora se estiver invulnerável; senão reduz a vida
    void heal(int amount); // Método que aumenta a vida, sem ultrapassar a vida máxima
    bool isDead() const; // Método para retornar se ator esta morto ou não
    bool isInvulnerable() const; // Método para retornar se ator esta invulnerável ou não (pisca quando toma dano)
    int getHealth() const; // Método para retornar a vida atual do ator
    int getMaxHealth() const; // Método para retornar a vida máxima do ator

protected:  // Membros protegidos: só a própria classe e suas classes filhas podem acessá-los

    // Atributos da classe Actor
    bool collidesWithWalls(const std::vector<Rectangle> &walls) const; // Método para verificar colisão com paredes, sem cópias e sem modificação
    void moveWithCollision(Vector2 displacement, const std::vector<Rectangle> &walls); // Método para mover o ator com colisão, sem cópias e sem modificação
    void updateInvulnerability(float dt); // Método para atualizar o estado de invulnerabilidade do ator, sem cópias e sem modificação
    
    float _speed; // Atributo que define a velocidade
    int _health; // Atributo que define a vida
    int _maxHealth; // Atributo que define a vida máxima
    float _invulnerabilityDuration; // Atributo que define a duração da invulnerabilidade
    float _invulnerabilityTimer; // Atributo que define o temporizador da invulnerabilidade
};