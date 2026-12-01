#include "core/audio/music_player.hpp"  // Inclui o cabeçalho da classe MusicPlayer

MusicPlayer::MusicPlayer() : _music{}, _loaded(false) {}  // Construtor: zera a música e marca como não carregada (o {} vazio é o corpo, não há mais nada a fazer)

MusicPlayer::~MusicPlayer() { unload(); }  // Destrutor: descarrega a música, se houver, ao destruir o objeto

bool MusicPlayer::load(const char *filePath)  // Carrega a música do arquivo indicado. Devolve true se deu certo
{
    unload();  // Descarrega a música anterior (se houver), para não vazar memória ao carregar outra
    if (!FileExists(filePath))  // Se o arquivo não existe no disco...
    {
        TraceLog(LOG_WARNING, "MusicPlayer: arquivo nao encontrado: %s", filePath);  // Escreve um aviso no console (nível WARNING) dizendo qual arquivo não foi encontrado
        return false;  // Falha: devolve false (o jogo continua normalmente, só que sem som)
    }
    _music = LoadMusicStream(filePath);  // Abre o arquivo como stream de música (ele toca aos poucos, sem carregar o arquivo inteiro)
    _loaded = IsMusicValid(_music);  // Confere se o raylib conseguiu ler a música (formato válido)
    if (_loaded) _music.looping = true;  // Se carregou, liga o loop: quando a música termina, ela recomeça sozinha
    return _loaded;  // Devolve se a música ficou pronta para tocar
}

void MusicPlayer::play()  { if (_loaded) PlayMusicStream(_music); }  // Toca a música, mas só se ela foi carregada (evita erro com música inexistente)
void MusicPlayer::stop()  { if (_loaded) StopMusicStream(_music); }  // Para a música, mas só se ela foi carregada
void MusicPlayer::update(){ if (_loaded) UpdateMusicStream(_music); }  // Alimenta o stream com mais dados do arquivo. Precisa rodar todo frame, senão o som engasga
void MusicPlayer::setVolume(float v) { if (_loaded) SetMusicVolume(_music, v); }  // Define o volume (0.0 a 1.0), mas só se a música foi carregada

void MusicPlayer::unload()  // Descarrega a música da memória e volta ao estado inicial
{
    if (_loaded)  // Só descarrega se existe algo carregado (protege contra chamar duas vezes)
    {
        UnloadMusicStream(_music);  // Libera o stream de música do raylib
        _music = {};  // Zera a estrutura Music, para não sobrar um stream antigo
        _loaded = false;  // Marca como não carregada
    }
}