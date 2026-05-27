#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

//Ventana
constexpr int   WIN_W        = 650;
constexpr int   WIN_H        = 655;
constexpr int   FPS_LIMIT    = 60;

//Carretera 
constexpr float ROAD_LEFT    = 65.f;
constexpr float ROAD_RIGHT   = 585.f;
constexpr float ROAD_W       = ROAD_RIGHT - ROAD_LEFT;  

//Carriles centros X de 4 carriles, 130px cada uno
const std::vector<float> LANES = { 130.f, 260.f, 390.f, 520.f };

//Carro
constexpr float CAR_W        = 46.f;
constexpr float CAR_H        = 80.f;
constexpr float PLAYER_Y     = WIN_H - 110.f;
constexpr float PLAYER_SPEED = 320.f;

//Niveles
constexpr int   SCORE_LVL2   = 100;
constexpr int   SCORE_LVL3   = 300;

//Velocidad base enemigos por nivel px/s
constexpr float ENEMY_SPEED_LVL1 = 280.f;
constexpr float ENEMY_SPEED_LVL2 = 420.f;
constexpr float ENEMY_SPEED_LVL3 = 580.f;

//Intervalo de aparecer, distribucion uniforme U(min, max) por nivel (segundos)
constexpr float SPAWN_MIN_LVL1 = 1.2f;
constexpr float SPAWN_MAX_LVL1 = 2.2f;
constexpr float SPAWN_MIN_LVL2 = 0.8f;
constexpr float SPAWN_MAX_LVL2 = 1.5f;
constexpr float SPAWN_MIN_LVL3 = 0.5f;
constexpr float SPAWN_MAX_LVL3 = 1.0f;

//Puntuacion
constexpr int   PTS_PER_DODGE = 10;

//Vidas
constexpr int   LIVES_1P = 3;
constexpr int   LIVES_2P = 1;

//color menu
namespace Colors {
    const sf::Color BG          {10,  12,  20};
    const sf::Color ROAD        {22,  25,  38};
    const sf::Color ROAD_BORDER {40,  44,  65};
    const sf::Color LANE_DASH   {60,  65,  90};
    const sf::Color ACCENT      {0,  255, 21};
    const sf::Color ACCENT2     {0, 255,  21};
    const sf::Color TEXT_MAIN   {230, 235, 255};
    const sf::Color TEXT_DIM    {110, 115, 145};
    const sf::Color PLAYER1_COL {60,  180, 255};
    const sf::Color PLAYER2_COL {255, 80,  160};
    const sf::Color HEART_COL   {255, 80,  100};
    const sf::Color GOLD        {255, 210, 60};

    const std::vector<sf::Color> ENEMY_PALETTE = {
        {255, 90,  90},
        {90,  230, 140},
        {255, 180, 50},
        {200, 90,  255},
        {50,  220, 220},
        {255, 130, 50},
        {180, 255, 100},
        {255, 100, 200},
    };
}

//Estados del juego
enum class GameState 
{
    MAIN_MENU,
    NAME_INPUT,
    PLAYING,
    PAUSED,
    LEVEL_TRANSITION,
    GAME_OVER,
    SCOREBOARD
};

enum class GameMode { SINGLE, TWO_PLAYER };
