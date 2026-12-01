#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "rooms/tilemap/tilemap.hpp"  // Inclui a classe TileMap, o mapa de tiles (chão e paredes) da sala
#include "rooms/door/door.hpp"  // Inclui a classe Door (as portas da sala)
#include "entities/enemy/enemy.hpp"  // Inclui a classe Enemy (os inimigos comuns)
#include "entities/mini_boss/mini_boss.hpp"  // Inclui a classe MiniBoss (o chefe)
#include "entities/pickup/pickup.hpp"  // Inclui a classe Pickup (a poção no chão)
#include "weapons/projectile/projectile.hpp"  // Inclui a classe Projectile (os tiros do jogador e dos inimigos)
#include <vector>  // Inclui std::vector, usado nas listas de inimigos, portas, projéteis e paredes
#include <string>  // Inclui std::string, usado nos caminhos dos arquivos

class Player;  // Declaração antecipada de Player: o room.hpp só usa referência a ele, então não precisa do include completo (evita include circular)

class Room {  // Declara a classe Room: uma sala do jogo, com mapa, inimigos, portas, loot e projéteis
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    Room();                                  // zera tudo (texturas inclusive): permite o array do World
    ~Room();                                 // chama unload()
    Room(const Room &) = delete;  // Desabilita o construtor de cópia (o TileMap guarda uma textura e não pode ser copiado)
    Room &operator=(const Room &) = delete;  // Desabilita a atribuição por cópia (mesmo motivo)

    bool load(const std::string &mapPath, const std::string &tilesetPath); // mapa + texturas dos inimigos, porta e poção
    void unload();  // Declara o método unload, que libera as texturas e esvazia as listas

    // Montagem (chame DEPOIS do load: os inimigos apontam para as texturas carregadas)
    // Posições de spawn = canto superior esquerdo do sprite, igual ao construtor do Player
    void addEnemy(float x, float y);  // Declara o método addEnemy: adiciona um inimigo comum na posição (x, y)
    void addBoss(float x, float y);  // Declara o método addBoss: adiciona o chefe na posição (x, y)
    void addDoor(const Door &door);  // Declara o método addDoor: adiciona uma porta à sala
    void addLoot(const Pickup &loot);        // loot fixo: só aparece quando a sala é limpa
    void setPlayerSpawn(Vector2 spawn);  // Declara o método setPlayerSpawn: define onde o jogador começa nesta sala

    void update(float dt, Player &player);  // Declara o método update: atualiza a sala inteira (recebe o jogador porque inimigos e itens interagem com ele)
    void draw() const;  // Declara o método draw (const: só lê a sala, não altera)

    void clearProjectiles();                                  // o World chama ao sair da sala (nenhum tiro fica "congelado" no ar)

    const std::vector<Rectangle> &getCollisionRects() const;  // paredes + portas trancadas
    std::vector<Projectile> &getPlayerProjectiles();          // o Player::shoot adiciona aqui
    const Door *getDoorTouching(const Rectangle &playerHitbox) const; // nullptr se nenhuma
    Vector2 getPlayerSpawn() const;  // Declara o getter getPlayerSpawn
    int getPixelWidth() const;  // Declara o getter getPixelWidth: largura da sala em pixels
    int getPixelHeight() const;  // Declara o getter getPixelHeight: altura da sala em pixels
    bool isCleared() const;  // Declara o getter isCleared: todos os inimigos já morreram?
    bool isBossDefeated() const;  // Declara o getter isBossDefeated: o chefe desta sala foi derrotado?

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    // Room::update é grande: dividi em etapas pequenas
    void updateEnemies(float dt, Player &player);      // alvo, update, attack, dano de contato
    void updateProjectiles(float dt, Player &player);  // movimento e acertos dos dois vetores
    void updateLoot(Player &player);                   // tryCollect, só se a sala estiver limpa
    void checkCleared();                               // todos mortos → limpa, destranca portas
    void rebuildCollisionRects();  // Declara o método rebuildCollisionRects: refaz a lista de colisão

    TileMap _tilemap;  // O mapa da sala (chão e paredes)
    Texture2D _enemyTexture;  // Textura dos inimigos comuns (a sala é a dona; os inimigos só guardam o endereço)
    Texture2D _bossTexture;  // Textura do chefe
    Texture2D _doorTexture;  // Textura das portas
    Texture2D _potionTexture;  // Textura da poção no chão
    std::vector<Enemy> _enemies;               // só inimigos comuns (evita slicing)
    std::vector<MiniBoss> _bosses;             // 0 ou 1; nunca apagado (isBossDefeated lê daqui)
    std::vector<Door> _doors;  // Lista de portas da sala
    std::vector<Pickup> _loot;  // Lista de itens de loot (só aparecem com a sala limpa)
    std::vector<Projectile> _playerProjectiles;  // Projéteis do jogador (acertam inimigos)
    std::vector<Projectile> _enemyProjectiles;  // Projéteis dos inimigos e do chefe (acertam o jogador)
    std::vector<Rectangle> _collisionRects;  // Lista de retângulos que bloqueiam o movimento: paredes mais portas trancadas
    Vector2 _playerSpawn;  // Posição onde o jogador começa nesta sala
    bool _cleared;                             // persiste: a sala não "respawna" (RF003)
};
