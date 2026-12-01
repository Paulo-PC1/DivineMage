#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "raylib.h"  // Inclui a biblioteca Raylib (Rectangle, Vector2 e Texture2D)

// Não é uma Entity: não anda, não tem vida. É uma área com um destino
class Door {  // Declara a classe Door
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    // closedFrame = qual frame do Door.png mostra a porta FECHADA (1 = vermelha, 2 = azul, 3 = roxa).
    // O frame 0 é sempre a porta ABERTA. Cada porta escolhe o frame que combina com a parede da sala
    Door(Rectangle area, int targetRoom, Vector2 spawnInTarget, int closedFrame = 1);  // Declara o construtor: área da porta, sala de destino, posição de chegada e frame da porta fechada (1 é o valor padrão)

    void lock();  // Declara o método lock: tranca a porta
    void unlock();                 // a Room destranca quando o último inimigo morre
    bool isLocked() const;  // Declara o getter isLocked: a porta está trancada?
    void draw() const;             // aberta e fechada têm aparências diferentes

    bool isTouching(const Rectangle &hitbox) const;  // true só se destrancada e houver contato
    Rectangle getArea() const;     // trancada, vira parede na lista de colisão da Room
    int getTargetRoom() const;  // Declara o getter getTargetRoom: índice da sala de destino
    Vector2 getSpawnInTarget() const;  // onde o jogador aparece na sala de destino

    // A Room entrega o endereço da textura da porta (ela é a dona). Se for nullptr ou id 0, desenha um placeholder
    void setTexture(const Texture2D *texture);  // Declara o método setTexture, que guarda o endereço da textura da porta

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    Rectangle _area;  // Área da porta no mundo (um tile de 32x32)
    int _targetRoom;  // Índice da sala para onde a porta leva
    Vector2 _spawnInTarget;  // Onde o jogador aparece na sala de destino
    bool _locked;  // Guarda se a porta está trancada
    int _closedFrame;           // frame usado quando a porta está trancada
    const Texture2D *_texture;  // NÃO é dono: a textura pertence à Room
};
