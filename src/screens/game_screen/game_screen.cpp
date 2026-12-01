// DivineMage - Shooter/src/screens/game_screen/game_screen.cpp
#include "game_screen.hpp" // Inclui a classe GameScreen para gerenciar a tela de gameplay do jogo
#include "core/config/config.hpp" // Inclui a classe Config para acessar as configurações do jogo
#include "raylib.h" // Inclui a biblioteca Raylib para manipulação de gráficos e entrada do usuário

// Construtor da classe GameScreen, responsável por inicializar o jogador, a câmera e o mundo do jogo.
// O _world e o _hud usam o construtor padrão, por isso não aparecem na lista
GameScreen::GameScreen() : _player(0.0f, 0.0f, 85.0f), // A posição de verdade vem da sala (logo abaixo, no corpo do construtor)
    _camera(_player.getCenter(), { Config::SCREEN_WIDTH / 2, Config::SCREEN_HEIGHT / 2 }, 0.0f, Config::CAMERA_ZOOM)  // Cria a câmera: alvo no centro do jogador, offset no centro da tela, rotação 0 e o zoom definido no Config
{
    _gameMusic.load(ASSETS_PATH "audio/music/gameplay.mp3");  // Carrega a música do jogo normal
    _bossMusic.load(ASSETS_PATH "audio/music/boss.mp3");  // Carrega a música da sala do chefe
    _gameMusic.setVolume(0.5f);  // Define o volume da música do jogo em 50%
    _bossMusic.setVolume(0.6f);  // Define o volume da música do chefe em 60%
    _gameMusic.play();  // Começa tocando a música do jogo normal
    // Carrega as 3 salas (mapas, inimigos, portas e loot)
    if (!_world.load())  // Se o mundo NÃO carregar...
    {
        TraceLog(LOG_ERROR, "GameScreen: nao carregou o mundo");  // Escreve um erro no console
    }

    // Coloca o jogador no ponto de partida da sala inicial
    Vector2 spawn = _world.getCurrentRoom().getPlayerSpawn();  // Pega a posição de partida da sala atual
    _player.setPosition(spawn.x, spawn.y);  // Coloca o jogador nessa posição

    // Informa à câmera o tamanho da sala e já a posiciona no jogador (evita um "pulo" no primeiro frame)
    _camera.setBounds((float)_world.getCurrentRoom().getPixelWidth(), (float)_world.getCurrentRoom().getPixelHeight());  // Informa à câmera o tamanho da sala atual (largura e altura em pixels)
    _camera.follow(_player.getCenter());  // Posiciona a câmera no jogador logo de início
}
    
// Destrutor da classe GameScreen, responsável por liberar recursos alocados para o jogador, o mundo e o HUD.
GameScreen::~GameScreen()  // Definição do destrutor do GameScreen
{
    _player.unload(); // Descarrega a textura do jogador
    _hud.unload(); // Descarrega a textura do HUD
    _world.unload(); // Descarrega as texturas de todas as salas
}

ScreenType GameScreen::update(float dt)  // Definição do método update
{
    if (IsKeyPressed(KEY_ESCAPE)) // Atalho: ESC volta ao menu (o Game desliga o ESC como tecla de fechar a janela)
    {
        return ScreenType::MAIN_MENU;  // Devolve MAIN_MENU: o Game troca para o menu
    }

    Room &room = _world.getCurrentRoom(); // A sala em que o jogador está agora

    _player.update(dt, room.getCollisionRects()); // Atualiza o jogador (movimento e colisão com paredes e portas trancadas)

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) // Botão esquerdo apertado: atira
    {
        Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), _camera.get()); // Converte a posição do mouse (tela) para a posição no mundo
        _player.shoot(mouseWorldPos, room.getPlayerProjectiles()); // Atira na direção do mouse (o tiro entra na lista de projéteis da sala)
    }

    _world.update(dt, _player); // Atualiza a sala: inimigos, projéteis, loot e troca de sala nas portas
    _gameMusic.update();  // Alimenta o stream da música do jogo (precisa rodar todo frame)
    _bossMusic.update();  // Alimenta o stream da música do chefe (precisa rodar todo frame)

    bool inBoss = _world.isInBossRoom();  // Guarda se o jogador está na sala do chefe agora
    if (inBoss && !_inBossRoom)        // acabou de entrar na sala do boss
    {
        _gameMusic.stop();  // Para a música normal (o jogador acabou de entrar na sala do chefe)
        _bossMusic.play();  // Começa a música do chefe
    }
    else if (!inBoss && _inBossRoom)   // voltou para a sala anterior
    {
        _bossMusic.stop();  // Para a música do chefe (o jogador saiu da sala do chefe)
        _gameMusic.play();  // Volta a tocar a música normal
    }
    _inBossRoom = inBoss;  // Guarda o estado atual para comparar no próximo frame

    // A sala pode ter mudado no update acima, então pega a sala atual de novo
    Room &currentRoom = _world.getCurrentRoom();  // Pega a sala atual de novo (pode ter mudado)
    _camera.setBounds((float)currentRoom.getPixelWidth(), (float)currentRoom.getPixelHeight());  // Informa à câmera o tamanho da sala atual
    _camera.follow(_player.getCenter()); // Atualiza a posição da câmera para seguir o jogador.

    if (_player.isDead())  // Se a vida do jogador chegou a zero...
    {
        return ScreenType::GAME_OVER; // Vida zerada: tela de game over
    }

    if (_world.isBossDefeated())  // Se o chefe foi derrotado...
    {
        return ScreenType::CREDITS; // Chefe derrotado: fim do jogo, vai para os créditos
    }

    return ScreenType::NONE; // Retorna NONE para indicar que não há mudança de tela.
}

void GameScreen::draw()  // Definição do método draw
{
    ClearBackground(BLACK); // Fundo preto (aparece só se a câmera mostrar algo fora da sala)

    BeginMode2D(_camera.get()); // Inicia o modo 2D com a câmera definida.
        _world.draw(); // Primeiro a sala (mapa, portas, loot, inimigos e projéteis), para o jogador aparecer por cima
        _player.draw(); // Desenha o jogador na tela.
    EndMode2D(); // Encerra o modo 2D com a câmera definida.

    _hud.draw(_player); // O HUD é desenhado FORA do modo 2D, para ficar fixo na tela e sem o zoom da câmera
}
