#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>
#include "Constants.h"
#include "Car.h"
#include "PRNG.h"
#include "ScoreManager.h"
#include <SFML/Audio.hpp>    

//datos de jugadores
struct DatosJugador 
{
    std::string          nombre;
    int                  puntaje  = 0;
    int                  vidas    = 0;
    int                  nivel    = 1;
    bool                 vivo     = true;
    std::unique_ptr<Car> carro;
    float                timerInv = 0.f;
};

class Game 
{
public:
    Game();
    void ejecutar();

private:
    //Ventana
    sf::RenderWindow ventana;
    sf::Font         fuente;
    sf::Music        musica;
    sf::Texture texturaFondo;
    sf::Sprite  spriteFondo;

    //Estado
    GameState  estado      = GameState::MAIN_MENU;
    GameMode   modo        = GameMode::SINGLE;
    int        numJugadores = 1;

    //Jugadores
    DatosJugador jugadores[2];
    int          objetivoNombre = 0;
    std::string  bufferTexto;

    //Enemigos
    std::vector<std::unique_ptr<Car>> enemigos;
    PRNG   prng;
    float  timerSpawn     = 0.f;
    float  intervaloSpawn = 1.6f;

    //Nivel
    int   nivelGlobal = 1;
    float timerNivel3 = 0.f;

    //Carretera
    struct LineaCarretera
    {
        sf::RectangleShape shape;
        float y;
    };
    std::vector<LineaCarretera> lineasCarretera;
    float desplazLinea = 0.f;

    //Transicion
    float timerTransicion = 0.f;
    int   nivelTransicion = 1;


    ScoreManager gestorPuntajes;

    //Particulas
    struct Particula {
        sf::CircleShape shape;
        sf::Vector2f    vel;
        float           vida, vidaMax;
    };
    std::vector<Particula> particulas;

    //H texto
    sf::Text crearTexto(const std::string& str, unsigned tam,
                        sf::Color col, float x, float y,
                        sf::Text::Style estilo = sf::Text::Regular);

    //Metodos principales
    void procesarEventos();
    void actualizar(float dt);
    void renderizar();

    //Subactualizaciones
    void actualizarJugando(float dt);
    void actualizarCarretera(float dt);
    void generarEnemigo();
    void verificarColisiones();
    void verificarNivel();
    void emitirParticulas(float x, float y, sf::Color col);
    void actualizarParticulas(float dt);

    //Subrenderizados
    void renderizarFondo();
    void renderizarCarretera();
    void renderizarHUD();
    void renderizarMenuPrincipal();
    void renderizarIngresarNombre();
    void renderizarPausa();
    void renderizarTransicionNivel();
    void renderizarFinJuego();
    void renderizarTablasPuntajes();

    //Utilidades
    void  iniciarJuego();
    void  reiniciarEnemigos();
    float velocidadEnemigo() const;
    int   jugadoresActivos() const;
    bool  cargarFuente();
};
