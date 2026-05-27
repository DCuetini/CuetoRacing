#include "Game.h"
#include <algorithm>

//procesar eventos
void Game::procesarEventos() {
    sf::Event ev;
    while (ventana.pollEvent(ev)) {
        if (ev.type == sf::Event::Closed)
            ventana.close();

        //Ingreso de nombre
        if (estado == GameState::NAME_INPUT) {
            if (ev.type == sf::Event::TextEntered) {
                char c = static_cast<char>(ev.text.unicode);
                if ((ev.text.unicode == 8) && !bufferTexto.empty()) {
                    bufferTexto.pop_back();  // backspace
                } else if (c >= 32 && c < 127 && bufferTexto.size() < 12) {
                    bufferTexto += c;
                }
            }
            if (ev.type == sf::Event::KeyPressed &&
                ev.key.code == sf::Keyboard::Enter && !bufferTexto.empty())
            {
                jugadores[objetivoNombre].nombre = bufferTexto;
                bufferTexto.clear();

                if (modo == GameMode::TWO_PLAYER && objetivoNombre == 0) {
                    objetivoNombre = 1;   //pide nombre al jugador 2
                } else {
                    iniciarJuego();
                }
            }
            return;
        }

        //Menu principal
        if (estado == GameState::MAIN_MENU) {
            if (ev.type == sf::Event::KeyPressed) {
                if (ev.key.code == sf::Keyboard::Num1 ||
                    ev.key.code == sf::Keyboard::Numpad1)
                {
                    modo          = GameMode::SINGLE;
                    numJugadores  = 1;
                    objetivoNombre = 0;
                    bufferTexto.clear();
                    estado = GameState::NAME_INPUT;
                }
                else if (ev.key.code == sf::Keyboard::Num2 ||
                         ev.key.code == sf::Keyboard::Numpad2)
                {
                    modo          = GameMode::TWO_PLAYER;
                    numJugadores  = 2;
                    objetivoNombre = 0;
                    bufferTexto.clear();
                    estado = GameState::NAME_INPUT;
                }
                else if (ev.key.code == sf::Keyboard::Num3 ||
                         ev.key.code == sf::Keyboard::Numpad3)
                {
                    estado = GameState::SCOREBOARD;
                }
                else if (ev.key.code == sf::Keyboard::Escape) {
                    ventana.close();
                }
            }
            return;
        }

        //tablero puntos
        if (estado == GameState::SCOREBOARD) {
            if (ev.type == sf::Event::KeyPressed &&
                (ev.key.code == sf::Keyboard::Escape ||
                 ev.key.code == sf::Keyboard::Enter))
                estado = GameState::MAIN_MENU;
            return;
        }

        //Pausa
        if (estado == GameState::PAUSED) {
            if (ev.type == sf::Event::KeyPressed) {
                if (ev.key.code == sf::Keyboard::Escape ||
                    ev.key.code == sf::Keyboard::P)
                    estado = GameState::PLAYING;
                else if (ev.key.code == sf::Keyboard::M)
                    estado = GameState::MAIN_MENU;
            }
            return;
        }

        //terminar juego
        if (estado == GameState::GAME_OVER) {
            if (ev.type == sf::Event::KeyPressed) {
                if (ev.key.code == sf::Keyboard::Enter ||
                    ev.key.code == sf::Keyboard::Space)
                {
                    objetivoNombre = 0;
                    bufferTexto.clear();
                    estado = GameState::NAME_INPUT;
                }
                else if (ev.key.code == sf::Keyboard::M ||
                         ev.key.code == sf::Keyboard::Escape)
                    estado = GameState::MAIN_MENU;
            }
            return;
        }

        //Jugando
        if (estado == GameState::PLAYING) {
            if (ev.type == sf::Event::KeyPressed &&
                (ev.key.code == sf::Keyboard::Escape ||
                 ev.key.code == sf::Keyboard::P))
                estado = GameState::PAUSED;
        }

        //Transicion de nivel
        if (estado == GameState::LEVEL_TRANSITION) {
            if (ev.type == sf::Event::KeyPressed &&
                ev.key.code == sf::Keyboard::Enter)
            {
                nivelGlobal = nivelTransicion;
                if (nivelGlobal == 3) timerNivel3 = 0.f;

                // Primer intervalo del nuevo nivel: U(min, max)
                float minI = (nivelGlobal == 2) ? SPAWN_MIN_LVL2 : SPAWN_MIN_LVL3;
                float maxI = (nivelGlobal == 2) ? SPAWN_MAX_LVL2 : SPAWN_MAX_LVL3;
                float u    = prng.nextFloat();
                intervaloSpawn = minI + (maxI - minI) * u;

                reiniciarEnemigos();
                estado = GameState::PLAYING;
            }
        }
    }

    //movimiento continuo de jugadores
    if (estado == GameState::PLAYING) {
        float spd = PLAYER_SPEED * (1.f / FPS_LIMIT);

        // En modo 2 jugadores cada uno tiene su mitad de la carretera
        // J1: carriles 0 y 1 (izquierda), J2: carriles 2 y 3 (derecha)
        float limIzqJ1 = ROAD_LEFT  + CAR_W / 2.f;
        float limDerJ1 = (modo == GameMode::TWO_PLAYER)
                         ? LANES[1] + CAR_W / 2.f   // hasta el borde derecho del carril 1
                         : ROAD_RIGHT - CAR_W / 2.f;

        float limIzqJ2 = LANES[2] - CAR_W / 2.f;    // desde el borde izquierdo del carril 2
        float limDerJ2 = ROAD_RIGHT - CAR_W / 2.f;

        //Jugador 1: flechas
        if (jugadores[0].vivo) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
                jugadores[0].carro->moveX(-spd);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
                jugadores[0].carro->moveX(spd);
            // Aplicar limites
            float x = jugadores[0].carro->getX();
            x = std::max(limIzqJ1, std::min(x, limDerJ1));
            jugadores[0].carro->setX(x);
        }

        //Jugador 2: A/D
        if (modo == GameMode::TWO_PLAYER && jugadores[1].vivo) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
                jugadores[1].carro->moveX(-spd);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
                jugadores[1].carro->moveX(spd);
            // Aplicar limites
            float x = jugadores[1].carro->getX();
            x = std::max(limIzqJ2, std::min(x, limDerJ2));
            jugadores[1].carro->setX(x);
        }
    }
}
