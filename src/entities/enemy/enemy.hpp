#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "entities/actor/actor.hpp"  // Inclui a classe Actor, que é a base do Enemy
#include "core/animation/animation.hpp"  // Inclui a classe Animation, para animar o inimigo andando
#include "weapons/projectile/projectile.hpp"  // Inclui a classe Projectile, usada na assinatura do método attack

class Enemy : public Actor {  // Declara a classe Enemy, que herda de Actor (o inimigo É um ator)
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    Enemy(float x, float y, const Texture2D &texture);  // inimigo comum, valores padrão

    void update(float dt, const std::vector<Rectangle> &walls) override; // persegue _target
    void draw() const override;  // Declara o draw (override, const: só lê o inimigo, não altera)

    // Gancho de ataque: a Room chama a cada frame. O inimigo comum não faz nada;
    // MiniBoss (e, no futuro, atiradores) sobrescrevem
    virtual void attack(std::vector<Projectile> &projectiles);  // Declara o método attack como virtual: classes filhas (MiniBoss) podem trocar o comportamento

    void setTarget(Vector2 targetPosition);  // a Room informa onde está o jogador (update não recebe o jogador)
    int getContactDamage() const;            // dano ao encostar, aplicado pela Room

protected:  // Membros protegidos: só a própria classe e suas classes filhas podem acessá-los
    // Para o MiniBoss informar frames, hitbox, velocidade, vida e dano próprios
    Enemy(float x, float y, const Texture2D &texture, int totalFrames,  // Declara o construtor protegido (só o Enemy e suas filhas podem usá-lo): frames, hitbox, velocidade, vida e dano de contato
          float hitboxOffsetX, float hitboxOffsetY, float hitboxWidth, float hitboxHeight,  // (continuação do construtor) dados do hitbox: deslocamento x e y, largura e altura
          float speed, int maxHealth, int contactDamage);  // (continuação do construtor) velocidade, vida máxima e dano de contato

    Vector2 _target;       // o MiniBoss lê para mirar a rajada
    int _contactDamage;  // Dano que o inimigo causa ao encostar no jogador

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    const Texture2D *_texture;  // NÃO é dono: a textura pertence à Room
    Animation _anim;  // Animação de andar do inimigo (recorta os frames da textura)
    bool _facingLeft;  // Guarda se o inimigo está olhando para a esquerda (para espelhar o desenho)
};