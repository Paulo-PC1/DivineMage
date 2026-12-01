//DivineMage - Shooter/src/entities/entity/entity.hpp
#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação

#include "raylib.h"  // Inclui a biblioteca Raylib (Rectangle e Vector2)
#include <vector>  // Inclui std::vector, usado na lista de paredes do update

class Entity {  // Declara a classe Entity, a base abstrata de tudo que existe no mundo
  
public:  // Membros públicos: qualquer código que use a classe pode acessá-los

    //Construtor da classe Entity
    Entity(float x, float y, float hitboxOffSetX, float hitboxOffSetY, float hitboxWidth, float hitboxHeight);  // Declara o construtor: posição inicial e os dados do hitbox (deslocamento, largura e altura)
    
    //Destrutor da classe Entity
    virtual ~Entity() = default;  // Destrutor virtual: apagar uma classe filha por um ponteiro Entity chama o destrutor certo
    
    virtual void update(float dt, const std::vector<Rectangle> &walls) = 0; // Método virtual puro para atualizar a entidade, deve ser implementado nas classes derivadas
    
    virtual void draw() const = 0; // Método virtual puro para desenhar a entidade, deve ser implementado nas classes derivadas
    
    Rectangle getHitbox() const; // Retorna a hitbox da entidade 
    
    Vector2 getCenter() const; // Retorna o centro da entidade 
    
    float getX() const; // Retorna a posição X da entidade
    float getY() const; // Retorna a posição Y da entidade
    void setPosition(float x, float y); // Define a posição da entidade
    
protected:  // Membros protegidos: só a própria classe e suas classes filhas podem acessá-los
    
    //Atributos da classe 
    float _x; // Define a posição X da entidade
    float _y; // Define a posição Y da Entidade
    float _hitboxOffSetX; // Define o deslocamento da hitbox em relação a posição X
    float _hitboxOffSetY; // Define o deslocamento da hitbox em relação a posição Y
    float _hitboxWidth; // Define a largura da hitbox
    float _hitboxHeight; // Define a altura da hitbox
};

