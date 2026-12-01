#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "rooms/room/room.hpp"  // Inclui a classe Room, que o World guarda em um array

class Player;  // Declaração antecipada de Player: o world.hpp só usa referência a ele (evita include circular)

// Guarda as 3 salas e sabe qual está ativa
class World {  // Declara a classe World, que guarda as 3 salas e sabe qual está ativa
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    World();  // Declara o construtor padrão do World

    bool load();       // carrega os 3 mapas e monta inimigos, portas e itens de cada sala
    void unload();  // Declara o método unload, que libera as 3 salas

    void update(float dt, Player &player);  // atualiza a sala atual e troca de sala ao tocar numa porta
    void draw() const;  // Declara o método draw (const: só lê o mundo, não altera)

    Room &getCurrentRoom();                 // a GameScreen precisa das paredes e dos projéteis
    bool isBossDefeated() const;            // dispara a tela de créditos
    
    bool isInBossRoom() const; // Verifica se esta na sala do boss

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    void changeRoom(int index, Vector2 spawn, Player &player);  // Declara o método changeRoom: índice da nova sala, posição de chegada e o jogador a ser reposicionado

    static constexpr int ROOM_COUNT = 3;  // Número de salas do jogo (static constexpr: uma constante da classe, calculada na compilação)
    Room _rooms[ROOM_COUNT];   // array simples: não exige copiar a Room
    int _currentRoom;  // Índice da sala em que o jogador está agora
};