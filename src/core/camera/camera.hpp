//DivineMage - Shooter/src/core/camera/camera.hpp
#pragma once // Diretiva de pré-processador para evitar múltiplas inclusões do mesmo arquivo
#include "raylib.h" // Inclui a biblioteca Raylib para manipulação de gráficos e entrada do usuário

// Classe GameCamera representa a câmera do jogo, incluindo seu alvo, offset, rotação e zoom
class GameCamera {  // Declara a classe GameCamera

    public:  // Membros públicos: qualquer código que use a classe pode acessá-los
        //Construtor, inicializa a câmera com alvo, offset, rotação e zoom
        explicit GameCamera(Vector2 target, Vector2 offset, float rotation, float zoom);  // Construtor da câmera (explicit: impede criar uma GameCamera por conversão automática sem querer)

        //Atualiza o alvo da câmera para seguir uma posição (ex: o jogador)
        void follow(Vector2 target);  // Declara o método follow, que faz a câmera seguir uma posição
                
        //Define o tamanho do mundo (da sala) em pixels, para a câmera não mostrar nada fora dele
        void setBounds(float worldWidth, float worldHeight);  // Declara o método setBounds, que informa o tamanho da sala à câmera

        //Getter: devolve a Camera2D "crua" do raylib, pronta pra BeginMode2D
        Camera2D get() const;  // Declara o getter get (const: só lê, não altera a câmera)

    private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)

        Camera2D _camera; // Camera2D do raylib, que contém as propriedades da câmera (offset, target, rotation, zoom)
        float _worldWidth; // Largura da sala em pixels (0 = limites ainda não definidos)
        float _worldHeight; // Altura da sala em pixels (0 = limites ainda não definidos)
};