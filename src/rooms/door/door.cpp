// DivineMage - Shooter/src/rooms/door/door.cpp
#include "rooms/door/door.hpp" // Inclui o cabeçalho da classe Door
#include <algorithm> // std::min

namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo
    constexpr int OPEN_FRAME = 0; // No Door.png, o frame 0 é sempre a porta aberta
}

// Construtor: a porta nasce TRANCADA (a Room a destranca quando todos os inimigos morrem)
Door::Door(Rectangle area, int targetRoom, Vector2 spawnInTarget, int closedFrame) :  // Definição do construtor da Door: área, sala de destino, posição de chegada e frame fechado
    _area(area),  // Guarda a área da porta
    _targetRoom(targetRoom),  // Guarda o índice da sala de destino
    _spawnInTarget(spawnInTarget),  // Guarda a posição de chegada na sala de destino
    _locked(true),  // A porta nasce trancada
    _closedFrame(closedFrame),  // Guarda o frame usado quando a porta está trancada
    _texture(nullptr) // A Room entrega a textura depois, com setTexture
{
    // Nada a fazer aqui: tudo já foi inicializado na lista acima
}

// Tranca a porta (ela volta a ser uma parede na colisão)
void Door::lock()  // Definição do método lock
{
    _locked = true;  // Marca a porta como trancada
}

// Destranca a porta (ela passa a levar para a outra sala)
void Door::unlock()  // Definição do método unlock
{
    _locked = false;  // Marca a porta como destrancada
}

bool Door::isLocked() const  // Definição do getter isLocked
{
    return _locked;  // Devolve se a porta está trancada
}

// Desenha a porta. O sprite Door.png tem 4 frames de 32x32 lado a lado:
// frame 0 = aberta, frame 1 = fechada vermelha, frame 2 = fechada azul, frame 3 = fechada roxa
void Door::draw() const  // Definição do método draw
{
    if (_texture != nullptr && _texture->id != 0) // Se o sprite existe
    {
        // Quantos frames cabem na imagem (largura da imagem dividida pela largura de um frame)
        int frameCount = (int)(_texture->width / _area.width);  // Calcula quantos frames existem: largura da imagem dividida pela largura de um frame

        // Trancada usa o frame fechado da sala; se a imagem tiver menos frames que isso
        // (ex: um Door.png antigo de 2 frames), usa o último frame que existe
        int closedFrame = std::max(0, std::min(_closedFrame, frameCount - 1)); // O max(0, ...) protege contra uma imagem menor que 1 frame
        int frame = _locked ? closedFrame : OPEN_FRAME;  // Escolhe o frame: o fechado se a porta está trancada, senão o aberto (frame 0)
        Rectangle sourceRec = { frame * _area.width, 0.0f, _area.width, _area.height }; // Recorte do frame dentro da folha
        DrawTextureRec(*_texture, sourceRec, Vector2{ _area.x, _area.y }, WHITE);  // Desenha o frame recortado na posição da porta (WHITE = cores originais)
        return;  // Sai do método (o sprite já foi desenhado, não precisa do placeholder)
    }

    // PLACEHOLDER: sem sprite (Door.png ainda não existe), desenha formas simples
    if (_locked)  // Se a porta está trancada...
    {
        DrawRectangleRec(_area, Color{ 70, 20, 20, 255 }); // Porta fechada: vermelho escuro
        DrawRectangleLinesEx(_area, 2.0f, RED);  // Desenha a borda vermelha da porta
        for (int i = 1; i < 4; ++i) // Três grades verticais, para parecer trancada
        {
            int barX = (int)(_area.x + i * (_area.width / 4.0f));  // Calcula a posição x de cada grade: divide a largura da porta em 4 partes
            DrawLine(barX, (int)_area.y, barX, (int)(_area.y + _area.height), RED);  // Desenha uma linha vertical (a grade) de cima até embaixo da porta
        }
    }
    else  // Senão (a porta está aberta)...
    {
        DrawRectangleRec(_area, Fade(SKYBLUE, 0.35f)); // Porta aberta: azul claro translúcido (parece um portal)
        DrawRectangleLinesEx(_area, 2.0f, SKYBLUE);  // Desenha a borda azul clara da porta
    }
}

// A porta leva para outra sala se estiver destrancada e o hitbox estiver encostando nela
bool Door::isTouching(const Rectangle &hitbox) const  // Definição do método isTouching: recebe o hitbox de quem pode estar tocando
{
    return !_locked && CheckCollisionRecs(_area, hitbox);  // Só devolve true se a porta NÃO está trancada E o hitbox encosta na área dela
}

// Área da porta (trancada, a Room a usa como parede)
Rectangle Door::getArea() const  // Definição do getter getArea
{
    return _area;  // Devolve a área da porta
}

// Índice da sala para onde a porta leva
int Door::getTargetRoom() const  // Definição do getter getTargetRoom
{
    return _targetRoom;  // Devolve o índice da sala de destino
}

// Onde o jogador aparece na sala de destino
Vector2 Door::getSpawnInTarget() const  // Definição do getter getSpawnInTarget
{
    return _spawnInTarget;  // Devolve a posição de chegada
}

// Guarda o endereço da textura (a Room é a dona dela)
void Door::setTexture(const Texture2D *texture)  // Definição do método setTexture
{
    _texture = texture;  // Guarda o endereço da textura
}
