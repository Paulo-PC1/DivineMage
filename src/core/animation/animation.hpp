//DivineMage - Shooter/src/core/animation/animation.hpp
#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação
#include "raylib.h"  // Inclui a biblioteca Raylib (Texture2D e Rectangle)

// Classe Animation representa uma animação, incluindo sua textura, número total de frames, tempo de atualização e frame atual
class Animation {  // Declara a classe Animation
    
    public:  // Membros públicos: qualquer código que use a classe pode acessá-los
        //Construtor, cria a animação dividindo a textura pelo número de frames
        explicit Animation(const Texture2D &texture, int totalFrames, float updateTime);  // Declara o construtor (explicit: impede conversões automáticas sem querer)
    
        //Atualiza o frame atual conforme o tempo passa
        void update(float dt);  // Declara o método update, que avança a animação conforme o tempo passa
        
        // Reseta a animação para o frame inicial
        void reset() { _currentFrame = 0; _frameTime = 0.0f; }  // Método reset escrito dentro da classe: volta ao primeiro frame e zera o cronômetro
        
        //Getter usado por quem for desenhar com essa animação (ex: Player::draw)
        Rectangle getFrameRec() const;  // Declara o getter getFrameRec (const: só lê, não altera a animação)
    
    private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)
        int _totalFrames; // Número total de frames da animação
        int _frameWidth; // Largura de cada frame
        int _frameHeigth; // Altura de cada frame (altura total da imagem)
        Rectangle _frameRec; // Retangulo para definir qual parte ira cortar da imagem
        int _currentFrame; // Frame atual
        float _frameTime; // Tempo de atualização do frame
        float _updateTime; // Tempo de atualização dos frames
};


