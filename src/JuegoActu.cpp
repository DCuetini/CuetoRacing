#include "Game.h"
#include <algorithm>
#include <cmath>

//update principal
void Game::actualizar(float dt) {
    if (estado == GameState::PLAYING)          actualizarJugando(dt);
    if (estado == GameState::LEVEL_TRANSITION) timerTransicion += dt;
    actualizarParticulas(dt);
}

//actualizarJugando
void Game::actualizarJugando(float dt) {
    actualizarCarretera(dt);

    //Timers de invencibilidad
    for (int i = 0; i < numJugadores; i++) {
        if (jugadores[i].timerInv > 0.f) jugadores[i].timerInv -= dt;
    }

    // Timer nivel 3: acumula tiempo para escalar velocidad
    if (nivelGlobal == 3) {
        timerNivel3 += dt;
        float shrink = std::min(timerNivel3 * 0.004f, 0.35f);
        float minI   = std::max(0.25f, SPAWN_MIN_LVL3 - shrink);
        float maxI   = std::max(0.40f, SPAWN_MAX_LVL3 - shrink);
        (void)minI; (void)maxI;
    }

    //actualizar enemigos
    float vel = velocidadEnemigo();
    for (auto& e : enemigos) e->update(dt, vel);

    //generar con intervalo uniforme
    timerSpawn += dt;
    if (timerSpawn >= intervaloSpawn) {
        timerSpawn = 0.f;
        generarEnemigo();

        // Sortear el SIGUIENTE intervalo: X = min + (max-min)*U(0,1)
        float minI, maxI;
        if (nivelGlobal == 1) {
            minI = SPAWN_MIN_LVL1; maxI = SPAWN_MAX_LVL1;
        } else if (nivelGlobal == 2) {
            minI = SPAWN_MIN_LVL2; maxI = SPAWN_MAX_LVL2;
        } else {
            float shrink = std::min(timerNivel3 * 0.004f, 0.35f);
            minI = std::max(0.25f, SPAWN_MIN_LVL3 - shrink);
            maxI = std::max(0.40f, SPAWN_MAX_LVL3 - shrink);
        }
        uint32_t raw = prng.next();
        float u = static_cast<float>(raw >> 8) / static_cast<float>(0xFFFFFF);
        intervaloSpawn = minI + (maxI - minI) * u;
    }

    //Puntaje por esquivar
    for (auto& e : enemigos) {
        if (e->scored) continue;
        for (int i = 0; i < numJugadores; i++) {
            if (!jugadores[i].vivo) continue;
            if (e->getY() > jugadores[i].carro->getY() + CAR_H) {
                if (!e->scored) {
                    e->scored = true;
                    for (int j = 0; j < numJugadores; j++)
                        if (jugadores[j].vivo) jugadores[j].puntaje += PTS_PER_DODGE;
                }
            }
        }
    }

    verificarColisiones();
    verificarNivel();

    // Eliminar enemigos fuera de pantalla
    enemigos.erase(
        std::remove_if(enemigos.begin(), enemigos.end(),
            [](const std::unique_ptr<Car>& e){ return e->isOffScreen(); }),
        enemigos.end()
    );

    //guardar puntos y terminar si todos muertos
    if (jugadoresActivos() == 0) {
        for (int i = 0; i < numJugadores; i++)
            gestorPuntajes.addScore(jugadores[i].nombre, jugadores[i].puntaje, jugadores[i].nivel);
        estado = GameState::GAME_OVER;
    }
}

//carretera movimiento
void Game::actualizarCarretera(float dt) {
    float velScroll = velocidadEnemigo() * 0.8f;
    desplazLinea += velScroll * dt;
    if (desplazLinea > 70.f) desplazLinea = 0.f;

    float laneXs[3] = {
        ROAD_LEFT + ROAD_W / 4.f,
        ROAD_LEFT + ROAD_W / 2.f,
        ROAD_LEFT + 3.f * ROAD_W / 4.f
    };

    int idx = 0;
    for (auto& rl : lineasCarretera) {
        int laneIdx = idx % 3;
        float xPos  = laneXs[laneIdx] - 3.f;
        float yPos  = (idx / 3) * 70.f + desplazLinea - 70.f;
        rl.shape.setPosition(xPos, yPos);
        idx++;
    }
}

//spawn de enemigos
void Game::generarEnemigo() {
    uint32_t raw1 = prng.next();
    int carrilIdx = static_cast<int>((raw1 >> 16) % static_cast<uint32_t>(LANES.size()));
    float xPos    = LANES[carrilIdx];

    uint32_t raw2 = prng.next();
    int colorIdx  = static_cast<int>((raw2 >> 16) % static_cast<uint32_t>(Colors::ENEMY_PALETTE.size()));
    sf::Color col = Colors::ENEMY_PALETTE[colorIdx];

    float yInicio = -CAR_H / 2.f - 20.f;

    auto enemigo = std::make_unique<Car>(CarRole::ENEMY, xPos, yInicio, col);
    enemigos.push_back(std::move(enemigo));
}

//Colisiones jugador vs enemigos
void Game::verificarColisiones() {
    for (int i = 0; i < numJugadores; i++) {
        if (!jugadores[i].vivo) continue;
        if (jugadores[i].timerInv > 0.f) continue;

        sf::FloatRect pb = jugadores[i].carro->getBounds();
        pb.left   += 6.f; pb.width  -= 12.f;
        pb.top    += 6.f; pb.height -= 12.f;

        for (auto& e : enemigos) {
            sf::FloatRect eb = e->getBounds();
            eb.left += 4.f; eb.width -= 8.f;
            eb.top  += 4.f; eb.height -= 8.f;

            if (pb.intersects(eb)) {
                emitirParticulas(jugadores[i].carro->getX(), jugadores[i].carro->getY(),
                              i == 0 ? Colors::PLAYER1_COL : Colors::PLAYER2_COL);

                jugadores[i].vidas--;
                jugadores[i].timerInv = 2.0f;

                if (jugadores[i].vidas <= 0)
                    jugadores[i].vivo = false;

                e->setY(WIN_H + 200.f);
                break;
            }
        }
    }
}

//Revision de nivel
void Game::verificarNivel() {
    int maxPuntaje = 0;
    for (int i = 0; i < numJugadores; i++)
        if (jugadores[i].vivo) maxPuntaje = std::max(maxPuntaje, jugadores[i].puntaje);

    int nuevoNivel = 1;
    if (maxPuntaje >= SCORE_LVL3) nuevoNivel = 3;
    else if (maxPuntaje >= SCORE_LVL2) nuevoNivel = 2;

    if (nuevoNivel > nivelGlobal) {
        nivelTransicion = nuevoNivel;
        timerTransicion = 0.f;
        for (int i = 0; i < numJugadores; i++)
            jugadores[i].nivel = nuevoNivel;
        estado = GameState::LEVEL_TRANSITION;
    }
}

//Particulas
void Game::emitirParticulas(float x, float y, sf::Color col) {
    
    particulas.reserve(particulas.size() + 16);
    for (int i = 0; i < 16; i++) {
        float angulo = prng.nextFloat() * 6.28318f;
        float speed  = 80.f + prng.nextFloat() * 160.f;
        float radio  = 3.f + prng.nextFloat() * 5.f;

        Particula p;
        p.vida   = 0.5f + prng.nextFloat() * 0.4f;
        p.vidaMax = p.vida;
        p.vel    = { std::cos(angulo) * speed, std::sin(angulo) * speed };
        p.shape.setRadius(radio);
        p.shape.setOrigin(radio, radio);
        p.shape.setPosition(x, y);
        p.shape.setFillColor(col);
        particulas.push_back(std::move(p));
    }
}

void Game::actualizarParticulas(float dt) {
    for (auto& p : particulas) {
        p.vida -= dt;
        p.shape.move(p.vel * dt);
        p.vel.y += 200.f * dt;
        float alfa = std::max(0.f, p.vida / p.vidaMax);
        sf::Color c = p.shape.getFillColor();
        c.a = static_cast<uint8_t>(alfa * 255.f);
        p.shape.setFillColor(c);
    }
    particulas.erase(
        std::remove_if(particulas.begin(), particulas.end(),
            [](const Particula& p){ return p.vida <= 0.f; }),
        particulas.end()
    );
}
