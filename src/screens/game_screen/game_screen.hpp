//DivineMAge - Shooter/src/screens/game_screen/game_screen.hpp
#pragma once // Diretiva de pré-processador para evitar múltiplas inclusões do mesmo arquivo    
#include "screens/screen/screen.hpp" // Inclui a classe Screen para gerenciar a tela do jogo
#include "entities/player/player.hpp" // Inclui a classe Player para gerenciar o jogador do jogo
#include "core/camera/camera.hpp" // Inclui a classe Camera para gerenciar a câmera do jogo
#include "core/audio/music_player.hpp" // Inclui a classe Music_Player para gerenciar o audio e musicas do jogo
#include "rooms/world/world.hpp" // Inclui a classe World para gerenciar as salas do jogo
#include "ui/hud/hud.hpp" // Inclui a classe Hud para gerenciar a interface do usuário (HUD) do jogo

// Classe GameScreen: Essa classe representa a tela de gameplay do jogo, onde o jogador controla o personagem e interage com o ambiente. Ela herda da classe Screen e implementa os métodos update e draw para atualizar e desenhar os elementos da tela de gameplay.
class GameScreen : public Screen {  // Declara a classe GameScreen, que herda de Screen (a tela de jogo É uma tela)

public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    GameScreen();  // Declara o construtor padrão
    
    ~GameScreen() override;  // Declara o destrutor (override: sobrescreve o destrutor virtual da classe Screen)
    
    ScreenType update(float dt) override; // Atualiza o estado da tela de gameplay, incluindo a lógica de movimentação, colisões e outros elementos. O parâmetro dt representa o tempo de atualização do frame (delta time).
    
    void draw() override; // Desenha os elementos da tela de gameplay na tela, incluindo o jogador, inimigos, cenário e HUD.   
    
private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    World _world; // Mundo: guarda as 3 salas (mapa, inimigos, portas, loot e projéteis de cada uma)
    Player _player; // Instancia da classe Player para gerenciar o jogador do jogo, incluindo sua posição, velocidade e animações.
    GameCamera _camera; // Instancia da classe GameCamera para gerenciar a câmera do jogo, incluindo sua posição e orientação.
    Hud _hud; // Interface do jogador (vida)
    MusicPlayer _gameMusic;  // Música de fundo do jogo normal
    MusicPlayer _bossMusic;  // Música de fundo da sala do chefe
    bool _inBossRoom = false;  // Guarda se o jogador estava na sala do chefe no frame anterior (valor inicial false escrito direto no atributo)
    
};
