#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "raylib.h"  // Inclui a biblioteca Raylib (o tipo Music e as funções de áudio)

// Toca UMA música em loop. Cada tela cria a sua (ou mais de uma, como a GameScreen)
class MusicPlayer {  // Declara a classe MusicPlayer, que cuida de uma música (carregar, tocar, parar e descarregar)
public:  // Membros públicos: qualquer código que use a classe pode acessá-los

    MusicPlayer();  // Construtor padrão: nasce sem nenhuma música carregada
    
    ~MusicPlayer();  // Destrutor: descarrega a música da memória quando o objeto é destruído
    MusicPlayer(const MusicPlayer &) = delete;            // Music não deve ser copiada
    MusicPlayer &operator=(const MusicPlayer &) = delete;  // Desabilita a atribuição por cópia (mesmo motivo do construtor de cópia acima)

    bool load(const char *filePath); // false se o arquivo não existir (o jogo continua, só sem som)
    void play();  // Começa a tocar a música (só faz efeito se ela foi carregada)
    void stop();  // Para a música (só faz efeito se ela foi carregada)
    void update();                   // PRECISA ser chamado todo frame, senão a música engasga e para
    void setVolume(float volume);    // 0.0f a 1.0f
    void unload();  // Descarrega a música da memória

private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
    Music _music;  // Stream de música do raylib (lê o arquivo aos poucos, sem carregá-lo inteiro na memória)
    bool _loaded;  // Guarda se a música foi carregada com sucesso (true) ou não (false)
};