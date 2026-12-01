//DivineMage - Shooter/src/entities/player/player.cpp
#include "entities/player/player.hpp" // Inclui o arquivo de cabeçalho da classe Player, que contém a declaração da classe e seus membros
#include "raymath.h" // Inclui a biblioteca Raymath para operações matemáticas, como normalização de vetores e cálculo de comprimento de vetores

//namespace para constantes do jogador
namespace {  // Namespace sem nome: tudo declarado aqui só pode ser usado dentro deste arquivo
    constexpr float HITBOX_OFFSET_X = 9.0f;  // Deslocamento x do hitbox em relação ao canto do sprite (pixels)
    constexpr float HITBOX_OFFSET_Y = 16.0f;  // Deslocamento y do hitbox em relação ao canto do sprite (pixels)
    constexpr float HITBOX_WIDTH    = 14.0f;  // Largura do hitbox (pixels)
    constexpr float HITBOX_HEIGHT   = 16.0f;  // Altura do hitbox (pixels)
    constexpr int   MAX_HEALTH      = 100;  // Vida máxima do jogador
    constexpr float INVULNERABILITY_DURATION = 0.5f; // Duração da invulnerabilidade em segundos
}

// Construtor, cria o jogador com posição inicial, velocidade e textura inicial
Player::Player(float x, float y, float speed) :  // Definição do construtor do Player: recebe posição inicial e velocidade
    Actor(x, y, HITBOX_OFFSET_X, HITBOX_OFFSET_Y, HITBOX_WIDTH, HITBOX_HEIGHT, speed, MAX_HEALTH), // Inicializa a posição e velocidade do jogador com os valores fornecidos
    _facingLeft(false), _isMoving(false), _wasMoving(false), // Inicializa as variáveis de direção e movimento do jogador como falso
    _idleTexture(loadTexture(ASSETS_PATH "sprites/player/Magu.png")), // Carrega a textura do jogador parado
    _walkTexture(loadTexture(ASSETS_PATH "sprites/player/Magu_Walk.png")), // Carrega a textura do jogador andando
    _idleAnim(_idleTexture, 6, 0.2f),   // ajuste 6 pro total de frames real do seu novo Player.png
    _walkAnim(_walkTexture, 6, 0.15f)   // ajuste 6 pro total de frames real do player_walking.png
    // _staff não aparece: usa o construtor padrão do Staff
{
    // _invulnerabilityDuration é membro da BASE, e a lista de inicialização só inicia membros da própria classe.
    // Por isso ele é ajustado aqui, no corpo do construtor (o Actor o iniciou com 0)
    _invulnerabilityDuration = INVULNERABILITY_DURATION;  // Define a duração da invulnerabilidade do jogador (o atributo pertence à base, então é ajustado aqui no corpo)
}


// Carrega a textura do jogador, redimensiona e inverte a imagem se necessário
Texture2D Player::loadTexture(const char *filePath)  // Definição do método loadTexture: carrega a imagem do arquivo
{
    
    Texture2D texture = LoadTexture(filePath); // Carrega a textura do jogador
    SetTextureFilter(texture, TEXTURE_FILTER_POINT); // Define o filtro de textura para ponto, garantindo que a textura seja renderizada com pixels nítidos, sem suavização
    return texture; // Retorna a textura carregada
}

// Atualiza o movimento, colisão e a textura do jogador
void Player::update(float dt, const std::vector<Rectangle> &walls)  // Definição do método update: recebe o tempo do frame e as paredes
{
    _isMoving = false; // Reseta a variável de movimento para falso no início da atualização

    // Calcula a direção do movimento com base nas teclas pressionadas
    Vector2 direction = { 0.0f, 0.0f };  // Cria o vetor de direção, começando parado (0, 0)
    if (IsKeyDown(KEY_W))  // Se a tecla W está pressionada...
    {
        direction.y -= 1.0f; // Se a tecla W estiver pressionada, move o jogador para cima (diminuindo a coordenada y)
    } 
    if (IsKeyDown(KEY_S))  // Se a tecla S está pressionada...
    {
        direction.y += 1.0f ;  // Soma 1 em y: o jogador vai para baixo (o eixo y cresce para baixo na tela)
    }
    if (IsKeyDown(KEY_A))  // Se a tecla A está pressionada...
    {
        direction.x -= 1.0f; // Se a tecla A estiver pressionada, move o jogador para a esquerda (diminuindo a coordenada x)   
    }
    if (IsKeyDown(KEY_D))  // Se a tecla D está pressionada...
    {
        direction.x += 1.0f; // Se a tecla D estiver pressionada, move o jogador para a direita (aumentando a coordenada x)
    } 
 
    // Normaliza a direção do movimento para garantir que a velocidade seja consistente em todas as direções
    if (Vector2Length(direction) > 0)  // Se há alguma direção (o comprimento do vetor é maior que zero), o jogador está tentando se mover
    {
        direction = Vector2Normalize(direction); // Normaliza o vetor de direção para que sua magnitude seja 1, garantindo movimento uniforme em todas as direções
        Vector2 displacement = Vector2Scale(direction, _speed * dt); // Calcula o deslocamento do jogador multiplicando a direção normalizada pela velocidade e pelo delta time (dt)
        moveWithCollision(displacement, walls); // Move o jogador com colisão, verificando se há paredes no caminho e ajustando a posição do jogador conforme necessário
        
        // Atualiza o estado de movimento e a direção do jogador com base na direção do movimento
        _isMoving = true;  // Marca que o jogador está se movendo neste frame
        if (direction.x != 0) _facingLeft = (direction.x < 0); // Se há movimento horizontal, guarda se o jogador olha para a esquerda (direção x negativa) ou para a direita
    }
    
    if (_isMoving && !_wasMoving) // Se o jogador começou a se mover, reseta a animação de caminhada
    { 
        _walkAnim.reset(); // Reseta a animação do jogador andando para o frame inicial
    }
    if (!_isMoving && _wasMoving) // Se o jogador parou de se mover, reseta a animação de parada
    {  
        _idleAnim.reset(); // Reseta a animação do jogador parado para o frame inicial
    }
    _wasMoving = _isMoving; // Atualiza o estado de movimento anterior para a próxima atualização
    
    // Atualiza a animação do jogador com base no estado de movimento
    if(_isMoving)  // Se o jogador está se movendo...
    {
        _walkAnim.update(dt); // Atualiza a animação do jogador andando
    }else  // Senão (está parado)...
    {
        _idleAnim.update(dt); // Atualiza a animação do jogador parado
    }
    
    updateInvulnerability(dt); // Desconta o tempo da invulnerabilidade (método do Actor)
    _staff.update(dt);         // [ARMA] Desconta o cooldown do cajado
}

// Desenha o jogador na tela
void Player::draw() const  // Definição do método draw
{
    // Opcional: pisca enquanto está invulnerável (apague estas 4 linhas se não quiser o efeito)
    if (isInvulnerable() && (int)(GetTime() * 10.0) % 2 == 0)  // Se está invulnerável E o tempo atual (em décimos de segundo) é par, pula o desenho: isso faz o jogador piscar
    {
        return; // não desenha neste instante, o que cria o piscar
    }
    
    const Animation &anim = _isMoving ? _walkAnim : _idleAnim; // Se animação atual for igual a se mover carrega a walkAnim se não a IdleAnim
    Texture2D currentTexture = _isMoving ? _walkTexture : _idleTexture; // Se textura atual for igual a se mover carrega a walkTexture se não a IdleTexture
    
    // Obtém o retângulo da animação atual para desenhar a parte correta da textura
    Rectangle sourceRec = anim.getFrameRec();  // Pega o recorte (retângulo) do frame atual dentro da folha de sprites
    if (_facingLeft){  // Se o jogador está virado para a esquerda...
        sourceRec.width = -sourceRec.width; // espelha na hora do desenho, sem uso de textura extra
    }
    // Desenha a textura do jogador na tela usando o retângulo da animação atual e a posição do jogador
    DrawTextureRec(currentTexture, sourceRec, Vector2{ _x, _y}, WHITE);  // Desenha o frame recortado na posição do jogador (WHITE = sem alterar as cores do sprite)
    
}

// [ARMA] Atira o cajado na direção do ponto de mira (em coordenadas do mundo)
void Player::shoot(Vector2 aimWorldPosition, std::vector<Projectile> &projectiles)  // Definição do método shoot
{
    if (!_staff.canShoot())  // Se a arma ainda está em cooldown (não pode atirar)...
    {
        return; // ainda em cooldown
    }

    Vector2 origin = getCenter(); // de onde o tiro sai (centro do hitbox, vindo do Entity)
    Vector2 direction = Vector2Subtract(aimWorldPosition, origin);  // Calcula o vetor da origem do tiro até o ponto de mira (destino menos origem)

    if (Vector2Length(direction) < 0.001f)  // Se o mouse está praticamente em cima da origem, o vetor é quase zero e não dá para normalizar
    {
        return; // mouse exatamente no centro: não existe direção para normalizar
    }

    direction = Vector2Normalize(direction);  // Normaliza o vetor (comprimento 1), ficando só a direção do tiro
    _staff.shoot(origin, direction, projectiles);  // Pede ao cajado para criar o projétil, na origem, nessa direção, dentro da lista de projéteis
}
 
// Descarrega a textura do jogador
void Player::unload()  // Definição do método unload
{
    UnloadTexture(_idleTexture); // Descarrega a textura do jogador parado da memoria
    UnloadTexture(_walkTexture); // Descarrega a textura do jogador andando da memoria

}
