#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "entities/entity/entity.hpp"  // Inclui a classe Entity, que é a base do Projectile

class Projectile : public Entity {  // Declara a classe Projectile, que herda de Entity (o projétil É uma entidade, mas não tem vida, então não herda de Actor)
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    // center = ponto de origem do tiro. O próprio projétil calcula o canto do hitbox
    // (o chamador não precisa se preocupar com offsets)
    Projectile(Vector2 center, Vector2 direction, float speed, int damage,  // Declara o construtor: centro de origem, direção, velocidade, dano, tempo de vida, raio...
               float lifetime, float radius, Color color);  // color: cor base da bola de fogo (tiro do jogador x tiro inimigo)

    void update(float dt, const std::vector<Rectangle> &walls) override; // anda, gasta vida, morre na parede
    void draw() const override;                                          // desenha uma bola de fogo (círculos, brilho e cauda)

    bool isAlive() const;   // a Room remove os que devolvem false
    void destroy();         // quando acerta alguém
    int getDamage() const;  // Declara o getter getDamage: quanto de dano o projétil causa ao acertar

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    Vector2 _direction;     // já normalizada
    float _speed;  // Velocidade do projétil (pixels por segundo)
    int _damage;  // Dano que o projétil causa ao acertar alguém
    float _lifetimeLeft;  // Tempo de vida que ainda resta (segundos); quando chega a zero o projétil some
    float _radius;          // também define o tamanho do hitbox
    Color _color;  // Cor base da bola de fogo
    bool _alive;  // Guarda se o projétil está vivo (false = a Room vai removê-lo)
};
