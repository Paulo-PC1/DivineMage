#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "entities/entity/entity.hpp"  // Inclui a classe Entity, que é a base do Pickup
#include "potions/health_potion/health_potion.hpp"  // Inclui a classe HealthPotion, que o Pickup guarda como membro

// Poção no chão. Usada automaticamente ao encostar, se a poção permitir
class Pickup : public Entity {  // Declara a classe Pickup, que herda de Entity (o item É uma entidade)
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    Pickup(float x, float y);  // Declara o construtor: só a posição, porque o item é sempre uma poção de vida

    void update(float dt, const std::vector<Rectangle> &walls) override; // pode ficar vazio
    void draw() const override;                                          // não desenha se já foi coletada

    // A Room chama quando o hitbox do jogador encosta. Devolve true se aplicou e foi coletada;
    // false se a poção não pôde ser usada (vida cheia): o item continua no lugar
    bool tryCollect(Actor &target);  // Declara o método tryCollect: tenta usar a poção em quem encostou (devolve se conseguiu)
    bool isCollected() const;  // Declara o getter isCollected: o item já foi coletado?

    // A Room entrega o endereço da textura da poção (ela é a dona). Se for nullptr ou id 0, desenha um placeholder
    void setTexture(const Texture2D *texture);  // Declara o método setTexture, que guarda o endereço da textura da poção

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    HealthPotion _potion;   // composição: a poção por valor, sem ponteiro e sem delete
    bool _collected;  // Guarda se o item já foi coletado (a Room remove os coletados)
    const Texture2D *_texture;  // NÃO é dono: a textura pertence à Room
};
