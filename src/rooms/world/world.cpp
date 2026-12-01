// DivineMage - Shooter/src/rooms/world/world.cpp
#include "rooms/world/world.hpp" // Inclui o cabeçalho da classe World
#include "entities/player/player.hpp" // Definição completa de Player (o world.hpp só tem a declaração antecipada)

// Constantes que só este arquivo usa (o namespace sem nome as esconde do resto do projeto)
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo

    constexpr const char *TILESET = ASSETS_PATH "tilesets/dungeon_tiles.png"; // O mesmo tileset serve para as 3 salas (cores diferentes)
    constexpr const char *MAP_ROOM_1    = ASSETS_PATH "maps/room1.json";  // Caminho do mapa da sala 1
    constexpr const char *MAP_ROOM_2    = ASSETS_PATH "maps/room2.json";  // Caminho do mapa da sala 2
    constexpr const char *MAP_ROOM_BOSS = ASSETS_PATH "maps/room_boss.json";  // Caminho do mapa da sala do chefe

    // Índices das salas dentro do array
    constexpr int ROOM_1    = 0;  // Índice da sala 1 no array
    constexpr int ROOM_2    = 1;  // Índice da sala 2 no array
    constexpr int ROOM_BOSS = 2;  // Índice da sala do chefe no array

    // Todas as salas têm 20 x 12 tiles de 32 px. A porta é o tile de vão na parede (coluna 0 ou 19, linha 5)
    constexpr float DOOR_Y = 160.0f;       // 5 * 32: a linha do vão
    constexpr float LEFT_DOOR_X = 0.0f;    // Coluna 0
    constexpr float RIGHT_DOOR_X = 608.0f; // 19 * 32: coluna 19
    constexpr float DOOR_SIZE = 32.0f;     // Um tile

    // Frame da porta FECHADA no Door.png: combina com a cor da parede de cada sala (o frame 0 é a porta aberta)
    constexpr int DOOR_FRAME_RED    = 1; // Sala 1 (parede vermelha)
    constexpr int DOOR_FRAME_BLUE   = 2; // Sala 2 (parede azul)
    constexpr int DOOR_FRAME_PURPLE = 3; // Sala do chefe (parede roxa)

    // Onde o jogador aparece depois de passar por uma porta (canto superior esquerdo do sprite)
    // Fica a 2 tiles de distância da porta, para não encostar nela de novo assim que chega
    constexpr float SPAWN_LEFT_X  = 64.0f;   // Logo depois da porta da esquerda
    constexpr float SPAWN_RIGHT_X = 544.0f;  // Logo antes da porta da direita
    constexpr float SPAWN_Y = 160.0f;        // Na linha das portas
}

// Construtor: começa na primeira sala (as salas do array já foram criadas vazias)
World::World() :  // Definição do construtor do World
    _currentRoom(ROOM_1)  // Começa na sala 1
{
    // Nada a fazer aqui: tudo já foi inicializado na lista acima
}

// Carrega as 3 salas e monta o conteúdo de cada uma (inimigos, portas e loot)
bool World::load()  // Definição do método load
{
    // ------------------------------------------------------ Sala 1 (inicial)
    if (!_rooms[ROOM_1].load(MAP_ROOM_1, TILESET))  // Carrega o mapa da sala 1 (se falhar, o método inteiro devolve false)
    {
        return false;  // Falha ao carregar: devolve false
    }
    _rooms[ROOM_1].setPlayerSpawn(Vector2{ 320.0f, 192.0f }); // Onde o jogador começa o jogo
    _rooms[ROOM_1].addEnemy(460.0f, 90.0f);  // Adiciona um inimigo na sala 1 (posição x, y)
    _rooms[ROOM_1].addEnemy(470.0f, 250.0f);  // Adiciona outro inimigo na sala 1
    _rooms[ROOM_1].addEnemy(480.0f, 280.0f);  // Adiciona mais um inimigo na sala 1
    _rooms[ROOM_1].addDoor(Door(Rectangle{ RIGHT_DOOR_X, DOOR_Y, DOOR_SIZE, DOOR_SIZE }, ROOM_2, Vector2{ SPAWN_LEFT_X, SPAWN_Y }, DOOR_FRAME_RED));  // Adiciona a porta da direita da sala 1: área, sala de destino, posição de chegada e frame vermelho
    _rooms[ROOM_1].addLoot(Pickup(300.0f, 170.0f)); // Poção que aparece ao limpar a sala

    // ------------------------------------------------------ Sala 2
    if (!_rooms[ROOM_2].load(MAP_ROOM_2, TILESET))  // Carrega o mapa da sala 2 (se falhar, o método inteiro devolve false)
    {
        return false;  // Falha ao carregar: devolve false
    }
    _rooms[ROOM_2].setPlayerSpawn(Vector2{ SPAWN_LEFT_X, SPAWN_Y });  // Define onde o jogador aparece ao entrar na sala 2
    _rooms[ROOM_2].addEnemy(320.0f, 64.0f);  // Adiciona um inimigo na sala 2
    _rooms[ROOM_2].addEnemy(500.0f, 200.0f);  // Adiciona outro inimigo na sala 2
    _rooms[ROOM_2].addEnemy(260.0f, 260.0f);  // Adiciona mais um inimigo na sala 2
    _rooms[ROOM_2].addEnemy(280.0f, 280.0f);  // Adiciona mais um inimigo na sala 2
    _rooms[ROOM_2].addEnemy(220.0f, 220.0f);  // Adiciona mais um inimigo na sala 2
    _rooms[ROOM_2].addDoor(Door(Rectangle{ LEFT_DOOR_X, DOOR_Y, DOOR_SIZE, DOOR_SIZE }, ROOM_1, Vector2{ SPAWN_RIGHT_X, SPAWN_Y }, DOOR_FRAME_BLUE));  // Adiciona a porta da esquerda da sala 2 (volta para a sala 1), com o frame azul
    _rooms[ROOM_2].addDoor(Door(Rectangle{ RIGHT_DOOR_X, DOOR_Y, DOOR_SIZE, DOOR_SIZE }, ROOM_BOSS, Vector2{ SPAWN_LEFT_X, SPAWN_Y }, DOOR_FRAME_BLUE));  // Adiciona a porta da direita da sala 2 (vai para a sala do chefe), com o frame azul
    _rooms[ROOM_2].addLoot(Pickup(300.0f, 170.0f));  // Adiciona a poção que aparece ao limpar a sala 2

    // ------------------------------------------------------ Sala do mini-boss
    if (!_rooms[ROOM_BOSS].load(MAP_ROOM_BOSS, TILESET))  // Carrega o mapa da sala do chefe (se falhar, o método inteiro devolve false)
    {
        return false;  // Falha ao carregar: devolve false
    }
    _rooms[ROOM_BOSS].setPlayerSpawn(Vector2{ SPAWN_LEFT_X, SPAWN_Y });  // Define onde o jogador aparece ao entrar na sala do chefe
    _rooms[ROOM_BOSS].addBoss(400.0f, 140.0f);  // Adiciona o chefe na sala
    _rooms[ROOM_BOSS].addEnemy(440.0f, 180.0f);  // Adiciona um inimigo comum na sala do chefe
    _rooms[ROOM_BOSS].addEnemy(380.0f, 120.0f);  // Adiciona outro inimigo comum na sala do chefe
    _rooms[ROOM_BOSS].addDoor(Door(Rectangle{ LEFT_DOOR_X, DOOR_Y, DOOR_SIZE, DOOR_SIZE }, ROOM_2, Vector2{ SPAWN_RIGHT_X, SPAWN_Y }, DOOR_FRAME_PURPLE));  // Adiciona a porta da esquerda da sala do chefe (volta para a sala 2), com o frame roxo

    _currentRoom = ROOM_1;  // Garante que o jogo começa na sala 1
    return true;  // Tudo carregado: devolve true
}

// Libera as 3 salas
void World::unload()  // Definição do método unload
{
    for (int i = 0; i < ROOM_COUNT; ++i)  // Para cada sala do array (i vai de 0 até ROOM_COUNT - 1)...
    {
        _rooms[i].unload();  // Libera as texturas e esvazia as listas da sala i
    }
}

// Atualiza a sala atual e troca de sala se o jogador tocar numa porta destrancada
void World::update(float dt, Player &player)  // Definição do método update
{
    _rooms[_currentRoom].update(dt, player);  // Atualiza a sala atual (inimigos, projéteis, loot, portas)

    const Door *door = _rooms[_currentRoom].getDoorTouching(player.getHitbox()); // nullptr se não tocou em nenhuma
    if (door != nullptr)  // Se o jogador está tocando uma porta destrancada...
    {
        changeRoom(door->getTargetRoom(), door->getSpawnInTarget(), player);  // Troca para a sala de destino da porta, na posição de chegada dela
    }
}

// Desenha a sala atual
void World::draw() const  // Definição do método draw
{
    _rooms[_currentRoom].draw();  // Desenha a sala atual
}

// A sala em que o jogador está agora (a GameScreen precisa das paredes e dos projéteis)
Room &World::getCurrentRoom()  // Definição do método getCurrentRoom (devolve a sala por referência, para quem chama poder alterá-la)
{
    return _rooms[_currentRoom];  // Devolve a sala atual
}

// O chefe foi derrotado? (dispara a tela de créditos)
bool World::isBossDefeated() const  // Definição do método isBossDefeated
{
    return _rooms[ROOM_BOSS].isBossDefeated();  // Pergunta à sala do chefe se o chefe foi derrotado
}

// Muda para outra sala e coloca o jogador na posição de chegada
void World::changeRoom(int index, Vector2 spawn, Player &player)  // Definição do método changeRoom
{
    if (index < 0 || index >= ROOM_COUNT)  // Se o índice da sala é inválido (negativo ou além da última sala)...
    {
        return; // Índice inválido: ignora (protege contra um erro de digitação ao montar as salas)
    }

    _rooms[_currentRoom].clearProjectiles(); // Nenhum tiro fica "congelado" na sala que ficou para trás
    _currentRoom = index;  // Guarda o índice da nova sala como sala atual
    player.setPosition(spawn.x, spawn.y); // Método do Entity
}
bool World::isInBossRoom() const  // Definição do método isInBossRoom
{
    return _currentRoom == ROOM_BOSS;  // Devolve true se a sala atual é a do chefe
}