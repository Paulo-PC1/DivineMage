//DivineMage - Shooter/src/core/camera/camera.cpp
#include "camera.hpp" // Inclui a Classe camera 
#include "raymath.h" // Inclui a biblioteca Raymath.h para uso de Clamp

// Função que inicializa a camera
GameCamera::GameCamera(Vector2 target, Vector2 offset, float rotation, float zoom) :  // Definição do construtor da câmera: recebe alvo, offset, rotação e zoom
    _worldWidth(0.0f), _worldHeight(0.0f) // Sem limites até alguém chamar setBounds
{
    
    _camera = { 0 }; // Inicializa a camera com o valor padrao 0
    _camera.target = target; // Define o ponto do mundo que a camera aponta
    _camera.offset = offset; // define onde o ponto do mundo que a camera aponta vai ser renderizado na tela
    _camera.rotation = rotation; // define a rocatção da camera
    _camera.zoom = zoom; // define o zoom da camera 
}
// Guarda o tamanho do mundo (da sala atual) em pixels
void GameCamera::setBounds(float worldWidth, float worldHeight)  // Definição do método setBounds: guarda o tamanho da sala
{
    _worldWidth = worldWidth;  // Guarda a largura da sala (em pixels) no atributo da câmera
    _worldHeight = worldHeight;  // Guarda a altura da sala (em pixels) no atributo da câmera
}

// função que atualiza a posição da camera para seguir o jogador, sem sair dos limites da sala
void GameCamera::follow(Vector2 target)  // Definição do método follow: recebe a posição que a câmera deve seguir
{
    // Meia visão: quanto do mundo a câmera enxerga de cada lado do alvo
    // (offset está em pixels de tela, e o zoom amplia o mundo, então divide-se pelo zoom)
    float halfViewX = _camera.offset.x / _camera.zoom;  // Meia visão em X: distância do centro da tela até a borda, convertida para unidades do mundo (offset em pixels dividido pelo zoom)
    float halfViewY = _camera.offset.y / _camera.zoom;  // Meia visão em Y: o mesmo cálculo para o eixo vertical

    // Só limita se os limites foram definidos (maiores que zero)
    if (_worldWidth > 0.0f && _worldHeight > 0.0f)  // Só aplica os limites se a largura e a altura da sala já foram informadas (maiores que zero)
    {
        // Eixo X
        if (_worldWidth > 2.0f * halfViewX)  // Se a sala é mais larga que a área visível (2 vezes a meia visão)...
        {
            target.x = Clamp(target.x, halfViewX, _worldWidth - halfViewX); // Sala maior que a visão: prende o alvo
        }
        else  // Senão (a sala é mais estreita que a tela)...
        {
            target.x = _worldWidth / 2.0f; // Sala menor que a visão: centraliza na sala
        }

        // Eixo Y
        if (_worldHeight > 2.0f * halfViewY)  // Se a sala é mais alta que a área visível...
        {
            target.y = Clamp(target.y, halfViewY, _worldHeight - halfViewY);  // Prende o alvo em Y entre a meia visão e (altura da sala - meia visão), assim a tela não mostra nada fora da sala
        }
        else  // Senão (a sala é mais baixa que a tela)...
        {
            target.y = _worldHeight / 2.0f;  // Centraliza a câmera na altura da sala
        }
    }

    _camera.target = target; // atualiza o ponto do mundo que a camera aponta
}


// Getter que retorna a camera "crua" do raylib
Camera2D GameCamera::get() const  // Definição do getter get: devolve a câmera do raylib
{
    return _camera; // retorna a camera "crua" do raylib
}