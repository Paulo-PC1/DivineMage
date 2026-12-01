// DivineMage - Shooter/src/rooms/room/room.cpp
#include "rooms/room/room.hpp" // Inclui o cabeçalho da classe Room
#include "entities/player/player.hpp" // Definição completa de Player (o room.hpp só tem a declaração antecipada)

// Caminhos dos sprites e funções auxiliares que só este arquivo usa (o namespace sem nome as esconde do resto do projeto)
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo

    // Enquanto o arquivo não existir, o jogo desenha formas simples no lugar (e não dá erro).
    constexpr const char *ENEMY_SPRITE  = ASSETS_PATH "sprites/enemy/Enemy_Walk.png";   // Folha horizontal de frames 32x32
    constexpr const char *BOSS_SPRITE   = ASSETS_PATH "sprites/enemy/Boss_Walk.png";    // Folha horizontal de frames 64x64
    constexpr const char *DOOR_SPRITE   = ASSETS_PATH "tilesets/door.png";           // 4 frames de 32x32: fechada 3 variações e aberta
    constexpr const char *POTION_SPRITE = ASSETS_PATH "sprites/potion/health_potion.png";  // 1 frame de 32x32

    // Carrega um sprite SE o arquivo existir. Se não existir, devolve uma textura zerada (id = 0), sem erro no console
    Texture2D loadSprite(const char *filePath)  // Função auxiliar loadSprite: carrega uma imagem só se o arquivo existir
    {
        Texture2D texture = {};  // Textura vazia (id = 0)
        if (FileExists(filePath)) // O arquivo já foi criado?
        {
            texture = LoadTexture(filePath);  // Carrega a textura do arquivo
            SetTextureFilter(texture, TEXTURE_FILTER_POINT); // Pixels nítidos, igual ao jogador
        }
        return texture;  // Devolve a textura (vazia, com id 0, se o arquivo não existia)
    }

    // Descarrega uma textura (se houver) e a zera, para uma segunda chamada não fazer nada
    void unloadSprite(Texture2D &texture)  // Função auxiliar unloadSprite: descarrega uma textura, recebida por referência para poder zerá-la
    {
        if (texture.id != 0)  // Só descarrega se a textura existe (id diferente de zero)
        {
            UnloadTexture(texture);  // Libera a textura da memória da placa de vídeo
            texture = {};  // Zera a estrutura, para uma segunda chamada não fazer nada
        }
    }
}

// Construtor: zera tudo (as texturas começam vazias, o que permite ao World criar um array de Room)
Room::Room() :  // Definição do construtor da Room
    _enemyTexture{},  // Textura dos inimigos começa vazia
    _bossTexture{},  // Textura do chefe começa vazia
    _doorTexture{},  // Textura da porta começa vazia
    _potionTexture{},  // Textura da poção começa vazia
    _playerSpawn{ 0.0f, 0.0f },  // Posição inicial do jogador começa em (0, 0) até alguém definir outra
    _cleared(false)  // A sala começa não limpa
{
    // Nada a fazer aqui: os vetores e o TileMap já nascem vazios
}

// Destrutor: garante que as texturas sejam liberadas
Room::~Room()  // Definição do destrutor da Room
{
    unload();  // Chama unload para liberar tudo
}

// Carrega o mapa e os sprites. Devolve false se o MAPA falhar (sprites ausentes não são erro)
bool Room::load(const std::string &mapPath, const std::string &tilesetPath)  // Definição do método load: caminho do mapa e do tileset
{
    if (!_tilemap.load(mapPath, tilesetPath))  // Se o mapa NÃO carregar...
    {
        TraceLog(LOG_ERROR, "Room: nao carregou o mapa %s", mapPath.c_str());  // Escreve um erro no console com o caminho do mapa que falhou
        return false;  // Devolve false: a sala não pode ser usada sem mapa
    }

    _enemyTexture  = loadSprite(ENEMY_SPRITE);  // Carrega o sprite dos inimigos (se o arquivo existir)
    _bossTexture   = loadSprite(BOSS_SPRITE);  // Carrega o sprite do chefe (se o arquivo existir)
    _doorTexture   = loadSprite(DOOR_SPRITE);  // Carrega o sprite da porta (se o arquivo existir)
    _potionTexture = loadSprite(POTION_SPRITE);  // Carrega o sprite da poção (se o arquivo existir)

    rebuildCollisionRects(); // Monta a lista de colisão com as paredes do mapa
    return true;  // Devolve true: o mapa carregou (sprites ausentes não são erro)
}

// Libera tudo que a sala carregou
void Room::unload()  // Definição do método unload
{
    // Os inimigos, portas e itens guardam o ENDEREÇO das texturas, então são apagados antes delas
    _enemies.clear();  // Esvazia a lista de inimigos
    _bosses.clear();  // Esvazia a lista de chefes
    _doors.clear();  // Esvazia a lista de portas
    _loot.clear();  // Esvazia a lista de loot
    _playerProjectiles.clear();  // Esvazia os projéteis do jogador
    _enemyProjectiles.clear();  // Esvazia os projéteis dos inimigos

    unloadSprite(_enemyTexture);  // Descarrega a textura dos inimigos
    unloadSprite(_bossTexture);  // Descarrega a textura do chefe
    unloadSprite(_doorTexture);  // Descarrega a textura da porta
    unloadSprite(_potionTexture);  // Descarrega a textura da poção

    _tilemap.unload();  // Descarrega o mapa (a textura do tileset)
}

// Adiciona um inimigo comum na posição indicada (canto superior esquerdo do sprite)
void Room::addEnemy(float x, float y)  // Definição do método addEnemy
{
    _enemies.emplace_back(x, y, _enemyTexture); // Cria o inimigo direto dentro do vetor
}

// Adiciona o chefe na posição indicada
void Room::addBoss(float x, float y)  // Definição do método addBoss
{
    _bosses.emplace_back(x, y, _bossTexture);  // Cria o chefe direto dentro da lista, passando a posição e a textura do chefe
}

// Adiciona uma porta (ela já nasce trancada)
void Room::addDoor(const Door &door)  // Definição do método addDoor: recebe a porta por referência constante (não copia à toa)
{
    _doors.push_back(door); // Guarda uma cópia da porta no vetor
    _doors.back().setTexture(&_doorTexture); // A cópia passa a usar a textura da sala
    rebuildCollisionRects(); // Porta trancada é parede, então a lista de colisão muda
}

// Adiciona um item de loot (ele só aparece quando a sala é limpa)
void Room::addLoot(const Pickup &loot)  // Definição do método addLoot
{
    _loot.push_back(loot);  // Guarda uma cópia do item de loot na lista
    _loot.back().setTexture(&_potionTexture);  // Entrega ao item (a cópia que está na lista) o endereço da textura da poção
}

void Room::setPlayerSpawn(Vector2 spawn)  // Definição do método setPlayerSpawn
{
    _playerSpawn = spawn;  // Guarda a posição de partida do jogador
}

// Atualiza a sala inteira, em uma ordem que evita bugs (veja cada etapa abaixo)
void Room::update(float dt, Player &player)  // Definição do método update
{
    updateEnemies(dt, player);     // 1. Inimigos se movem, atacam e machucam o jogador
    updateProjectiles(dt, player); // 2. Projéteis se movem e acertam alvos (inimigos mortos são removidos aqui)
    checkCleared();                // 3. Se não sobrou ninguém, limpa a sala e destranca as portas
    updateLoot(player);            // 4. Se a sala está limpa, o jogador pode pegar o loot
}

// Inimigos: perseguem, atacam e causam dano ao encostar
void Room::updateEnemies(float dt, Player &player)  // Definição do método updateEnemies
{
    Vector2 playerCenter = player.getCenter(); // Onde está o jogador (os inimigos mirão nesse ponto)
    Rectangle playerHitbox = player.getHitbox();  // Guarda o hitbox do jogador (os inimigos testam contato com ele)

    for (Enemy &enemy : _enemies)  // Para cada inimigo comum da lista (por referência, para alterar o original)...
    {
        enemy.setTarget(playerCenter); // Informa o alvo (o update não recebe o jogador)
        enemy.update(dt, _collisionRects); // Persegue, sem atravessar paredes nem portas trancadas
        enemy.attack(_enemyProjectiles); // O inimigo comum não faz nada aqui, mas o gancho já está pronto

        if (CheckCollisionRecs(enemy.getHitbox(), playerHitbox)) // Encostou no jogador?
        {
            player.takeDamage(enemy.getContactDamage()); // A invulnerabilidade do jogador evita dano a cada frame
        }
    }

    for (MiniBoss &boss : _bosses)  // Para cada chefe da lista...
    {
        if (boss.isDead())  // Se o chefe está morto...
        {
            continue; // Chefe morto não faz nada
        }

        boss.setTarget(playerCenter);  // Informa ao chefe onde está o jogador
        boss.update(dt, _collisionRects);  // Atualiza o chefe (perseguição e cooldown), sem atravessar paredes nem portas trancadas
        boss.attack(_enemyProjectiles); // A rajada de projéteis do chefe

        if (CheckCollisionRecs(boss.getHitbox(), playerHitbox))  // Se o hitbox do chefe encosta no do jogador...
        {
            player.takeDamage(boss.getContactDamage());  // Causa o dano de contato do chefe ao jogador
        }
    }
}

// Projéteis: movem, acertam alvos e os mortos são removidos
void Room::updateProjectiles(float dt, Player &player)  // Definição do método updateProjectiles
{
    // Projéteis do jogador: acertam inimigos
    for (Projectile &projectile : _playerProjectiles)  // Para cada projétil do jogador...
    {
        projectile.update(dt, _collisionRects); // Anda e morre na parede
        if (!projectile.isAlive())  // Se o projétil morreu ao se mover (parede ou tempo)...
        {
            continue; // Já morreu (parede ou tempo), não precisa testar acertos
        }

        for (Enemy &enemy : _enemies)  // Para cada inimigo comum...
        {
            if (enemy.isDead())  // Se este inimigo já morreu...
            {
                continue; // Já foi morto por outro projétil neste frame
            }
            if (CheckCollisionRecs(projectile.getHitbox(), enemy.getHitbox()))  // Se o hitbox do projétil encosta no do inimigo...
            {
                enemy.takeDamage(projectile.getDamage()); // Causa o dano
                projectile.destroy(); // O projétil some ao acertar
                break; // Um projétil acerta só um alvo
            }
        }

        if (!projectile.isAlive())  // Se o projétil já morreu ao acertar um inimigo comum...
        {
            continue; // Já acertou um inimigo comum, não testa o chefe
        }

        for (MiniBoss &boss : _bosses)  // Para cada chefe...
        {
            if (boss.isDead())  // Se o chefe já morreu...
            {
                continue;  // Pula para o próximo chefe
            }
            if (CheckCollisionRecs(projectile.getHitbox(), boss.getHitbox()))  // Se o hitbox do projétil encosta no do chefe...
            {
                boss.takeDamage(projectile.getDamage());  // Causa o dano do projétil ao chefe
                projectile.destroy();  // O projétil some ao acertar
                break;  // Sai do laço: um projétil acerta só um alvo
            }
        }
    }

    // Projéteis dos inimigos: acertam o jogador
    for (Projectile &projectile : _enemyProjectiles)  // Para cada projétil dos inimigos...
    {
        projectile.update(dt, _collisionRects);  // Move o projétil (e ele morre ao bater na parede ou no fim do tempo)
        if (!projectile.isAlive())  // Se o projétil morreu...
        {
            continue;  // Pula para o próximo projétil
        }

        if (CheckCollisionRecs(projectile.getHitbox(), player.getHitbox()))  // Se o hitbox do projétil encosta no do jogador...
        {
            player.takeDamage(projectile.getDamage());  // Causa o dano do projétil ao jogador
            projectile.destroy();  // O projétil some ao acertar
        }
    }

    // Remove os mortos. O laço vai de TRÁS PARA FRENTE para o erase não fazer o laço pular elementos
    for (int i = (int)_playerProjectiles.size() - 1; i >= 0; --i)  // Laço de trás para frente sobre os projéteis do jogador (i começa no último índice e vai até zero)
    {
        if (!_playerProjectiles[i].isAlive())  // Se o projétil na posição i está morto...
        {
            _playerProjectiles.erase(_playerProjectiles.begin() + i);  // Apaga da lista o elemento na posição i (begin() + i é o iterador dessa posição)
        }
    }

    for (int i = (int)_enemyProjectiles.size() - 1; i >= 0; --i)  // Laço de trás para frente sobre os projéteis dos inimigos
    {
        if (!_enemyProjectiles[i].isAlive())  // Se o projétil na posição i está morto...
        {
            _enemyProjectiles.erase(_enemyProjectiles.begin() + i);  // Apaga da lista o elemento na posição i
        }
    }

    // Os acertos acima podem ter matado inimigos comuns: remove-os (o chefe NUNCA é removido)
    for (int i = (int)_enemies.size() - 1; i >= 0; --i)  // Laço de trás para frente sobre os inimigos comuns
    {
        if (_enemies[i].isDead())  // Se o inimigo na posição i está morto...
        {
            _enemies.erase(_enemies.begin() + i);  // Apaga da lista o inimigo na posição i
        }
    }
}

// Verifica se a sala foi limpa. Se foi: marca, destranca as portas e apaga os tiros inimigos que sobraram
void Room::checkCleared()  // Definição do método checkCleared
{
    if (_cleared)  // Se a sala já foi limpa antes...
    {
        return; // Já foi limpa antes (a sala não "respawna")
    }

    if (!_enemies.empty())  // Se ainda sobrou algum inimigo comum na lista...
    {
        return; // Ainda há inimigos comuns vivos (os mortos já foram removidos)
    }

    for (const MiniBoss &boss : _bosses)  // Para cada chefe da lista (const: só leitura)...
    {
        if (!boss.isDead())  // Se o chefe ainda está vivo...
        {
            return; // O chefe ainda está vivo
        }
    }

    _cleared = true; // Ninguém sobrou
    _enemyProjectiles.clear(); // Os tiros dos inimigos somem junto com eles

    for (Door &door : _doors)  // Para cada porta (sem const, porque destrancar altera a porta)...
    {
        door.unlock(); // Destranca todas as portas
    }
    rebuildCollisionRects(); // As portas destrancadas deixam de ser parede
}

// Loot: só pode ser pego com a sala limpa
void Room::updateLoot(Player &player)  // Definição do método updateLoot
{
    if (!_cleared)  // Se a sala ainda não foi limpa...
    {
        return; // O loot só aparece depois de limpar a sala
    }

    Rectangle playerHitbox = player.getHitbox();  // Guarda o hitbox do jogador

    for (Pickup &loot : _loot)  // Para cada item de loot...
    {
        if (CheckCollisionRecs(loot.getHitbox(), playerHitbox)) // O jogador encostou no item?
        {
            loot.tryCollect(player); // Usa a poção. Com a vida cheia ela NÃO é usada e o item fica no lugar
        }
    }

    // Remove os itens já coletados (de trás para frente, pelo mesmo motivo dos projéteis)
    for (int i = (int)_loot.size() - 1; i >= 0; --i)  // Laço de trás para frente sobre o loot (para o erase não pular elementos)
    {
        if (_loot[i].isCollected())  // Se o item na posição i já foi coletado...
        {
            _loot.erase(_loot.begin() + i);  // Apaga o item coletado da lista
        }
    }
}

// Desenha a sala, de trás para frente (o que vem depois fica por cima)
void Room::draw() const  // Definição do método draw
{
    _tilemap.draw(); // Chão e paredes

    for (const Door &door : _doors)  // Para cada porta (const: só leitura)...
    {
        door.draw();  // Desenha a porta
    }

    if (_cleared) // O loot só existe depois de limpar a sala
    {
        for (const Pickup &loot : _loot)  // Para cada item de loot...
        {
            loot.draw();  // Desenha o item
        }
    }

    for (const Enemy &enemy : _enemies)  // Para cada inimigo comum...
    {
        enemy.draw();  // Desenha o inimigo
    }

    for (const MiniBoss &boss : _bosses)  // Para cada chefe...
    {
        if (!boss.isDead()) // Chefe morto não é desenhado (mas continua no vetor)
        {
            boss.draw();  // Desenha o chefe
        }
    }

    for (const Projectile &projectile : _playerProjectiles)  // Para cada projétil do jogador...
    {
        projectile.draw();  // Desenha o projétil
    }

    for (const Projectile &projectile : _enemyProjectiles)  // Para cada projétil dos inimigos...
    {
        projectile.draw();  // Desenha o projétil
    }
}

// Apaga todos os projéteis (o World chama ao sair da sala)
void Room::clearProjectiles()  // Definição do método clearProjectiles
{
    _playerProjectiles.clear();  // Apaga todos os projéteis do jogador
    _enemyProjectiles.clear();  // Apaga todos os projéteis dos inimigos
}

// Refaz a lista de colisão: paredes do mapa + portas que estão trancadas
void Room::rebuildCollisionRects()  // Definição do método rebuildCollisionRects
{
    _collisionRects = _tilemap.getWallRects(); // Começa com uma cópia das paredes do mapa

    for (const Door &door : _doors)  // Para cada porta da sala...
    {
        if (door.isLocked())  // Se a porta está trancada...
        {
            _collisionRects.push_back(door.getArea()); // Porta trancada bloqueia como uma parede
        }
    }
}

const std::vector<Rectangle> &Room::getCollisionRects() const  // Definição do getter getCollisionRects (devolve uma referência constante: não copia a lista)
{
    return _collisionRects;  // Devolve a lista de colisão
}

std::vector<Projectile> &Room::getPlayerProjectiles()  // Definição do getter getPlayerProjectiles (devolve referência sem const, para o jogador poder adicionar tiros)
{
    return _playerProjectiles;  // Devolve a lista de projéteis do jogador
}

// Devolve a porta que o hitbox está tocando (e que está destrancada), ou nullptr se nenhuma
const Door *Room::getDoorTouching(const Rectangle &playerHitbox) const  // Definição do método getDoorTouching (devolve um ponteiro: nullptr significa que nenhuma porta foi tocada)
{
    for (const Door &door : _doors)  // Para cada porta da sala...
    {
        if (door.isTouching(playerHitbox))  // Se esta porta está destrancada e o hitbox encosta nela...
        {
            return &door; // O & devolve o ENDEREÇO da porta dentro do vetor
        }
    }
    return nullptr;  // Nenhuma porta foi tocada: devolve nullptr
}

Vector2 Room::getPlayerSpawn() const  // Definição do getter getPlayerSpawn
{
    return _playerSpawn;  // Devolve a posição de partida do jogador
}

int Room::getPixelWidth() const  // Definição do getter getPixelWidth
{
    return _tilemap.getPixelWidth();  // Pergunta ao mapa a largura em pixels
}

int Room::getPixelHeight() const  // Definição do getter getPixelHeight
{
    return _tilemap.getPixelHeight();  // Pergunta ao mapa a altura em pixels
}

bool Room::isCleared() const  // Definição do getter isCleared
{
    return _cleared;  // Devolve se a sala já foi limpa
}

// O chefe foi derrotado? (só é verdade se a sala TEM um chefe e todos estão mortos)
bool Room::isBossDefeated() const  // Definição do método isBossDefeated
{
    if (_bosses.empty())  // Se a sala não tem nenhum chefe...
    {
        return false; // Esta sala não tem chefe
    }

    for (const MiniBoss &boss : _bosses)  // Para cada chefe da lista...
    {
        if (!boss.isDead())  // Se algum chefe ainda está vivo...
        {
            return false;  // Devolve false: ainda há chefe vivo
        }
    }
    return true;  // Todos os chefes estão mortos: devolve true
}
