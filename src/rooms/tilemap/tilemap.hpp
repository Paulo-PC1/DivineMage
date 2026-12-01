// DivineMage - Shooter/src/rooms/tilemap/tilemap.hpp
#pragma once // Diretiva de pré-processador para evitar múltiplas inclusões do mesmo arquivo  
#include <vector>  // Inclui std::vector, usado nas camadas e nos retângulos de colisão
#include "raylib.h"  // Inclui a biblioteca Raylib (Rectangle e Texture2D)
#include <string>  // Inclui std::string, usado nos caminhos dos arquivos
 

// Classe Tilemap representa um mapa de tiles (blocos) em um jogo, permitindo a manipulação e renderização de tiles em uma grade.
class TileMap {  // Declara a classe TileMap
  
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    
    // Construtor da classe 
    TileMap();  // Declara o construtor padrão (sem parâmetros: os dados vêm depois, do método load)
    
    // Destrutor da classe
    ~TileMap();  // Declara o destrutor, que descarrega a textura
    
    TileMap(const TileMap &) = delete;  // Desabilita o construtor de cópia (copiar uma textura duplicaria só o identificador da placa de vídeo)
    
    TileMap &operator=(const TileMap &) = delete;  // Desabilita a atribuição por cópia (mesmo motivo)
    
    // Método para carregar as texturas do jogo (Lê json e textura e devolve true ou false)
    bool load(const std::string &jsonPath, const std::string &tilesetPath);  // Declara o método load: caminho do JSON do mapa e caminho da imagem do tileset (const &: sem copiar o texto)
    
    // Método para descarregar as texturas (chama GameScreen)
    void unload();  // Declara o método unload
    
    // Método para desenhar o mapa (tileset) na tela (_ground e depois _walls)
    void draw() const;  // Declara o método draw (const: só lê o mapa, não altera)
    
    // Método para pegar(devolver) os rects para colisão
    const std::vector<Rectangle> &getWallRects() const;  // Declara o getter getWallRects (devolve referência constante: sem copiar a lista)
    
    // Método para devolver tamanho da sala em pixels
    int getPixelWidth() const;  // Declara o getter getPixelWidth: largura do mapa em pixels
    int getPixelHeight() const;  // Declara o getter getPixelHeight: altura do mapa em pixels
    
private:  // Membros privados: só a própria classe pode acessá-los (encapsulamento)

    int _width;    // Largura da sala EM TILES (20)
    int _height;   // Altura da sala EM TILES (12)
    int _tileSize; // Tamanho de CADA tile em pixels (32), lido do JSON
    int _firstGid; // Usado para achar o tile no Png (vem de tilesets)
    int _columns; // Usado para achar o tile no Png (vem de tilesets)
    std::vector<int> _ground; // Contém os gids da camada do chao
    std::vector<int> _walls; // Contém os gids da camada da parede
    std::vector<Rectangle> _wallRects; // Contém um retângulo por tile de parede (para colisão)
    Texture2D _tileset; // Contém a textura do mapa (dungeon_tiles.png)
    
};