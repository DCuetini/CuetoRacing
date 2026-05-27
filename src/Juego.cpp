#include "Game.h"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cmath>

//Constructor
Game::Game()
    : ventana(sf::VideoMode(WIN_W, WIN_H), "CUETO RACING",
             sf::Style::Close | sf::Style::Titlebar),
      prng(static_cast<uint32_t>(std::time(nullptr)))
{
    ventana.setFramerateLimit(FPS_LIMIT);
    cargarFuente();

    //lineas de carretera
    for (int i = 0; i < 12; i++) 
    {
        LineaCarretera rl;
        rl.shape.setSize({6.f, 40.f});
        rl.shape.setFillColor(Colors::LANE_DASH);
        rl.y = static_cast<float>(i * 70);
        lineasCarretera.push_back(std::move(rl));
    }
    
    if (musica.openFromFile("assets/musica.ogg"))
    {
        musica.setLoop(true);
        musica.setVolume(50.f);
        musica.play();
    }
    if (texturaFondo.loadFromFile("assets/fondo.png")) 
    {
        spriteFondo.setTexture(texturaFondo);
       
        float escX = WIN_W / (float)texturaFondo.getSize().x;
        float escY = WIN_H / (float)texturaFondo.getSize().y;
        spriteFondo.setScale(escX, escY);
        spriteFondo.setColor(sf::Color(255, 255, 255, 130));
    }
}

//fuente
bool Game::cargarFuente()
{
    return fuente.loadFromFile("assets/arial.ttf");
};

//ayuda crearTexto
sf::Text Game::crearTexto(const std::string& str, unsigned tam,
                           sf::Color col, float x, float y,
                           sf::Text::Style estilo)
{
    sf::Text t;
    t.setFont(fuente);
    t.setString(str);
    t.setCharacterSize(tam);
    t.setFillColor(col);
    t.setStyle(estilo);
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    t.setPosition(x, y);
    return t;
}

//Bucle principal
void Game::ejecutar() {
    sf::Clock reloj;
    while (ventana.isOpen()) {
        float dt = reloj.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;
        procesarEventos();
        actualizar(dt);
        renderizar();
    }
}

//iniciar juego
void Game::iniciarJuego() {
    nivelGlobal    = 1;
    timerSpawn     = 0.f;
    timerNivel3    = 0.f;
    desplazLinea   = 0.f;
    enemigos.clear();
    particulas.clear();

    //Primer intervalo distribucion uniforme U(min,max) nivel 1


    float u = prng.nextFloat();
    intervaloSpawn = SPAWN_MIN_LVL1 + (SPAWN_MAX_LVL1 - SPAWN_MIN_LVL1) * u;

    //Jugador 1
    jugadores[0].nombre  = jugadores[0].nombre;
    jugadores[0].puntaje = 0;
    jugadores[0].vidas   = (modo == GameMode::SINGLE) ? LIVES_1P : LIVES_2P;
    jugadores[0].nivel   = 1;
    jugadores[0].vivo    = true;
    jugadores[0].timerInv = 0.f;
    jugadores[0].carro   = std::make_unique<Car>(
        CarRole::PLAYER, LANES[1], PLAYER_Y, Colors::PLAYER1_COL, 0);

    //Jugador 2
    if (modo == GameMode::TWO_PLAYER) {
        jugadores[1].puntaje = 0;
        jugadores[1].vidas   = LIVES_2P;
        jugadores[1].nivel   = 1;
        jugadores[1].vivo    = true;
        jugadores[1].timerInv = 0.f;
        jugadores[1].carro   = std::make_unique<Car>(
            CarRole::PLAYER, LANES[2], PLAYER_Y, Colors::PLAYER2_COL, 1);
    }

    estado = GameState::PLAYING;
}

//ayudas
float Game::velocidadEnemigo() const {
    switch (nivelGlobal) {
        case 1:  return ENEMY_SPEED_LVL1;
        case 2:  return ENEMY_SPEED_LVL2;
        default:
            //Nivel 3 velocidad 1200
            return std::min(1200.f, ENEMY_SPEED_LVL3 + timerNivel3 * 20.f);
    }
}

int Game::jugadoresActivos() const {
    int c = 0;
    for (int i = 0; i < numJugadores; i++)
        if (jugadores[i].vivo) c++;
    return c;
}

void Game::reiniciarEnemigos() {
    enemigos.clear();
    timerSpawn = 0.f;
}
