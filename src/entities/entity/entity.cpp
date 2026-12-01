#include "entities/entity/entity.hpp"  // Inclui o cabeçalho da classe Entity

Entity::Entity(float x, float y, float hitboxOffSetX, float hitboxOffSetY, float hitboxWidth, float hitboxHeight) :  // Definição do construtor da Entity
    _x(x), _y(y), _hitboxOffSetX(hitboxOffSetX), _hitboxOffSetY(hitboxOffSetY), _hitboxWidth(hitboxWidth), _hitboxHeight(hitboxHeight) {}  // Lista de inicialização: guarda a posição e os dados do hitbox nos atributos
    
Rectangle Entity::getHitbox() const {  // Definição do método getHitbox: monta o retângulo de colisão no mundo
    
    return {  // Devolve um Rectangle com os 4 valores abaixo (x, y, largura e altura)
        _x + _hitboxOffSetX, // Calcula a coordenada x do canto superior esquerdo da hitbox adicionando o deslocamento à posição x
        _y + _hitboxOffSetY, // Calcula a coordenada y do canto superior esquerdo da hitbox adicionando o deslocamento à posição y
        _hitboxWidth,        // Define a largura da hitbox
        _hitboxHeight        // Define a altura da hitbox
    };
}

Vector2 Entity::getCenter() const {  // Definição do método getCenter: calcula o centro do hitbox
    
    Rectangle centerHitbox = getHitbox();  // Pega o hitbox atual (posição + deslocamento + tamanho) e guarda numa variável local
    return {  // Devolve um Vector2 com os 2 valores abaixo (x e y do centro)
        centerHitbox.x + centerHitbox.width / 2.0f, // Calcula a coordenada x do centro da hitbox adicionando metade da largura à coordenada x do canto superior esquerdo
        centerHitbox.y + centerHitbox.height / 2.0f // Calcula a coordenada y do centro da hitbox adicionando metade da altura à coordenada y do canto superior esquerdo
    };
}

// Getters
float Entity::getX() const  // Definição do getter getX
{ 
    return _x;  // Devolve a posição x
}

float Entity::getY() const  // Definição do getter getY
{
    return _y;  // Devolve a posição y
}

void Entity::setPosition(float x, float y)  // Definição do método setPosition: muda a posição da entidade
{
    _x = x; // Atualiza a posição x da entidade
    _y = y; // Atualiza a posição y da entidade
}