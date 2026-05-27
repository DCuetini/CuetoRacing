#include "Game.h"
#include <sstream>
#include <iomanip>
#include <cmath>

//render principal
void Game::renderizar() {
    ventana.clear(Colors::BG);
    renderizarFondo();

    switch (estado) {
        case GameState::MAIN_MENU:    renderizarMenuPrincipal();    break;
        case GameState::NAME_INPUT:   renderizarIngresarNombre();   break;
        case GameState::SCOREBOARD:   renderizarTablasPuntajes();   break;
        case GameState::PLAYING:
        case GameState::PAUSED:
            renderizarCarretera();
            for (auto& e : enemigos) e->draw(ventana);
            //dibujar jugadores parpadeo si invencible
            for (int i = 0; i < numJugadores; i++) {
                if (!jugadores[i].vivo) continue;
                bool parpadeo = jugadores[i].timerInv > 0.f &&
                             (static_cast<int>(jugadores[i].timerInv * 8) % 2 == 0);
                if (!parpadeo) jugadores[i].carro->draw(ventana);
            }
            for (auto& p : particulas) ventana.draw(p.shape);
            renderizarHUD();
            if (estado == GameState::PAUSED) renderizarPausa();
            break;
        case GameState::LEVEL_TRANSITION:
            renderizarCarretera();
            for (auto& e : enemigos) e->draw(ventana);
            for (int i = 0; i < numJugadores; i++)
                if (jugadores[i].vivo) jugadores[i].carro->draw(ventana);
            renderizarHUD();
            renderizarTransicionNivel();
            break;
        case GameState::GAME_OVER: renderizarFinJuego(); break;
        default: break;
    }

    ventana.display();
}

//Fondo
void Game::renderizarFondo() {
    //Franjas
    sf::RectangleShape franja;
    franja.setSize({ROAD_LEFT, (float)WIN_H});
    franja.setFillColor(sf::Color(14, 16, 26));
    franja.setPosition(0.f, 0.f);
    ventana.draw(franja);
    franja.setPosition(ROAD_RIGHT, 0.f);
    ventana.draw(franja);

    //lineas de acera decorativas
    for (int i = 0; i < WIN_H / 40 + 1; i++) {
        float yy = static_cast<float>(i * 40) + std::fmod(desplazLinea, 40.f);
        sf::RectangleShape linea({ROAD_LEFT, 2.f});
        linea.setFillColor(sf::Color(30, 33, 50, 80));
        linea.setPosition(0.f, yy);
        ventana.draw(linea);
        linea.setPosition(ROAD_RIGHT, yy);
        ventana.draw(linea);
    }
}

//Carretera
void Game::renderizarCarretera() {
    //Asfalto
    sf::RectangleShape asfalto({ROAD_W, (float)WIN_H});
    asfalto.setPosition(ROAD_LEFT, 0.f);
    asfalto.setFillColor(Colors::ROAD);
    ventana.draw(asfalto);

    //Bordes de carretera
    sf::RectangleShape borde({4.f, (float)WIN_H});
    borde.setFillColor(sf::Color(200, 210, 230, 200));
    borde.setPosition(ROAD_LEFT, 0.f);
    ventana.draw(borde);
    borde.setPosition(ROAD_RIGHT - 4.f, 0.f);
    ventana.draw(borde);

    //Lineas de carril
    for (auto& rl : lineasCarretera) ventana.draw(rl.shape);
}

//hud
void Game::renderizarHUD() {
    //Panel superior
    sf::RectangleShape panelTop({(float)WIN_W, 50.f});
    panelTop.setFillColor(sf::Color(10, 12, 22, 220));
    panelTop.setPosition(0.f, 0.f);
    ventana.draw(panelTop);

    //Nivel
    auto txtNivel = crearTexto("LVL " + std::to_string(nivelGlobal),
                            18, Colors::ACCENT, WIN_W / 2.f, 25.f, sf::Text::Bold);
    ventana.draw(txtNivel);

    //Jugador 1
    {
        auto txtNombre = crearTexto(jugadores[0].nombre, 14, Colors::PLAYER1_COL, 80.f, 16.f);
        ventana.draw(txtNombre);
        auto txtPuntaje = crearTexto(std::to_string(jugadores[0].puntaje), 18,
                                  Colors::TEXT_MAIN, 80.f, 34.f, sf::Text::Bold);
        ventana.draw(txtPuntaje);

        //Vidas corazones
        for (int i = 0; i < jugadores[0].vidas; i++) {
            sf::CircleShape corazon(7.f);
            corazon.setFillColor(Colors::HEART_COL);
            corazon.setPosition(20.f + i * 18.f, 52.f);
            ventana.draw(corazon);
        }
    }

    //Jugador 2
    if (modo == GameMode::TWO_PLAYER) {
        auto txtNombre = crearTexto(jugadores[1].nombre, 14, Colors::PLAYER2_COL,
                                 WIN_W - 80.f, 16.f);
        ventana.draw(txtNombre);
        auto txtPuntaje = crearTexto(std::to_string(jugadores[1].puntaje), 18,
                                  Colors::TEXT_MAIN, WIN_W - 80.f, 34.f, sf::Text::Bold);
        ventana.draw(txtPuntaje);

        for (int i = 0; i < jugadores[1].vidas; i++) {
            sf::CircleShape corazon(7.f);
            corazon.setFillColor(Colors::PLAYER2_COL);
            corazon.setPosition(WIN_W - 35.f - i * 18.f, 52.f);
            ventana.draw(corazon);
        }

        //indicador Jugador muerto
        if (!jugadores[1].vivo) {
            auto txtOut = crearTexto("OUT", 13, Colors::TEXT_DIM, WIN_W - 80.f, 34.f);
            ventana.draw(txtOut);
        }
    }

    //controles noti
    auto txtPausa = crearTexto("[P] Pausa", 12, Colors::TEXT_DIM, WIN_W / 2.f, WIN_H - 10.f);
    ventana.draw(txtPausa);
}

//Menu Principal
void Game::renderizarMenuPrincipal() {
    ventana.draw(spriteFondo);
    
    sf::RectangleShape overlay({ (float)WIN_W, (float)WIN_H });
    overlay.setFillColor(sf::Color(0, 0, 0, 140));
    ventana.draw(overlay);

    //Lineas decorativas de velocidad
    for (int i = 0; i < 8; i++) 
    {
        float yy = 100.f + i * 90.f;
        sf::RectangleShape linea({(float)prng.nextInt(40, 120), 2.f});
        linea.setFillColor(sf::Color(Colors::ACCENT.r, Colors::ACCENT.g,
                                    Colors::ACCENT.b, 40));
        linea.setPosition(prng.nextFloat() * WIN_W, yy);
        ventana.draw(linea);
    }

    //Titulo
    auto titulo = crearTexto("CUETO RACING", 48, Colors::ACCENT,
                           WIN_W / 2.f, 140.f, sf::Text::Bold);
    ventana.draw(titulo);

    auto sub = crearTexto("SIMULACION  |  Diego Alberto Cueto Duque",
                         12, Colors::TEXT_DIM, WIN_W / 2.f, 188.f);
    ventana.draw(sub);

    //Linea separadora
    sf::RectangleShape sep({260.f, 2.f});
    sep.setOrigin(130.f, 1.f);
    sep.setFillColor(Colors::ACCENT);
    sep.setPosition(WIN_W / 2.f, 212.f);
    ventana.draw(sep);

    //Opciones
    auto op1 = crearTexto("[1]  1 Jugador", 22, Colors::TEXT_MAIN, WIN_W / 2.f, 272.f);
    auto op2 = crearTexto("[2]  2 Jugadores  (local)", 22, Colors::TEXT_MAIN, WIN_W / 2.f, 316.f);
    auto op3 = crearTexto("[3]  Tabla de Puntajes", 22, Colors::TEXT_MAIN, WIN_W / 2.f, 360.f);
    auto op4 = crearTexto("[Esc]  Salir", 18, Colors::TEXT_DIM, WIN_W / 2.f, 410.f);
    ventana.draw(op1); ventana.draw(op2);
    ventana.draw(op3); ventana.draw(op4);

    //Controles
    sf::RectangleShape caja({340.f, 100.f});
    caja.setOrigin(170.f, 50.f);
    caja.setPosition(WIN_W / 2.f, 530.f);
    caja.setFillColor(sf::Color(20, 24, 40));
    caja.setOutlineThickness(1.f);
    caja.setOutlineColor(Colors::ROAD_BORDER);
    ventana.draw(caja);

    auto ctrl = crearTexto("CONTROLES", 13, Colors::ACCENT, WIN_W / 2.f, 490.f, sf::Text::Bold);
    ventana.draw(ctrl);
    auto c1 = crearTexto("J1: Flechas Izq / Der", 14, Colors::TEXT_MAIN, WIN_W / 2.f, 514.f);
    auto c2 = crearTexto("J2: A / D", 14, Colors::TEXT_MAIN, WIN_W / 2.f, 536.f);
    auto c3 = crearTexto("Pausa: P o Esc", 13, Colors::TEXT_DIM, WIN_W / 2.f, 558.f);
    ventana.draw(c1); ventana.draw(c2); ventana.draw(c3);
}

//Ingreso de nombre
void Game::renderizarIngresarNombre() {
    sf::RectangleShape overlay({(float)WIN_W, (float)WIN_H});
    overlay.setFillColor(sf::Color(8, 10, 20, 255));
    ventana.draw(overlay);

    std::string quien = (objetivoNombre == 0) ? "JUGADOR 1" : "JUGADOR 2";
    sf::Color   colQuien = (objetivoNombre == 0) ? Colors::PLAYER1_COL : Colors::PLAYER2_COL;

    auto t1 = crearTexto(quien, 28, colQuien, WIN_W / 2.f, 260.f, sf::Text::Bold);
    ventana.draw(t1);

    auto t2 = crearTexto("Ingresa tu nombre:", 20, Colors::TEXT_MAIN, WIN_W / 2.f, 310.f);
    ventana.draw(t2);

    //Caja de texto
    sf::RectangleShape caja({300.f, 50.f});
    caja.setOrigin(150.f, 25.f);
    caja.setPosition(WIN_W / 2.f, 370.f);
    caja.setFillColor(sf::Color(20, 24, 40));
    caja.setOutlineThickness(2.f);
    caja.setOutlineColor(colQuien);
    ventana.draw(caja);

    std::string display = bufferTexto + "|";
    auto txtInput = crearTexto(display, 22, Colors::TEXT_MAIN, WIN_W / 2.f, 370.f);
    ventana.draw(txtInput);

    auto hint = crearTexto("[Enter] para continuar", 15, Colors::TEXT_DIM,
                          WIN_W / 2.f, 430.f);
    ventana.draw(hint);
}

//Pausa
void Game::renderizarPausa()
{
    sf::RectangleShape overlay({(float)WIN_W, (float)WIN_H});
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    ventana.draw(overlay);

    sf::RectangleShape caja({320.f, 220.f});
    caja.setOrigin(160.f, 110.f);
    caja.setPosition(WIN_W / 2.f, WIN_H / 2.f);
    caja.setFillColor(sf::Color(12, 15, 28));
    caja.setOutlineThickness(2.f);
    caja.setOutlineColor(Colors::ACCENT);
    ventana.draw(caja);

    auto titulo = crearTexto("PAUSA", 36, Colors::ACCENT,
                           WIN_W / 2.f, WIN_H / 2.f - 70.f, sf::Text::Bold);
    ventana.draw(titulo);

    auto c1 = crearTexto("[P / Esc]  Continuar", 20, Colors::TEXT_MAIN,
                        WIN_W / 2.f, WIN_H / 2.f);
    auto c2 = crearTexto("[M]  Menu Principal", 20, Colors::TEXT_DIM,
                        WIN_W / 2.f, WIN_H / 2.f + 44.f);
    ventana.draw(c1); ventana.draw(c2);
}

//transicion de nivel
void Game::renderizarTransicionNivel() {
    sf::RectangleShape overlay({(float)WIN_W, (float)WIN_H});
    overlay.setFillColor(sf::Color(0, 0, 0, 180));
    ventana.draw(overlay);

    auto t1 = crearTexto("NIVEL " + std::to_string(nivelTransicion),
                        50, Colors::GOLD, WIN_W / 2.f, WIN_H / 2.f - 55.f, sf::Text::Bold);
    ventana.draw(t1);

    std::string msg = (nivelTransicion == 3)
        ? "Velocidad maxima!  Sin vidas extras."
        : "Velocidad aumenta!";
    auto t2 = crearTexto(msg, 17, Colors::TEXT_MAIN, WIN_W / 2.f, WIN_H / 2.f + 10.f);
    ventana.draw(t2);

    auto t3 = crearTexto("[Enter] para continuar", 15, Colors::TEXT_DIM,
                        WIN_W / 2.f, WIN_H / 2.f + 55.f);
    ventana.draw(t3);
}

//perder
void Game::renderizarFinJuego() {
    sf::RectangleShape overlay({(float)WIN_W, (float)WIN_H});
    overlay.setFillColor(sf::Color(8, 10, 20, 250));
    ventana.draw(overlay);

    auto t1 = crearTexto("SE ACABO", 46, Colors::ACCENT2,
                        WIN_W / 2.f, 160.f, sf::Text::Bold);
    ventana.draw(t1);

    //resultados de cada jugador
    float yy = 250.f;
    for (int i = 0; i < numJugadores; i++) {
        sf::Color col = (i == 0) ? Colors::PLAYER1_COL : Colors::PLAYER2_COL;
        auto txtNombre = crearTexto(jugadores[i].nombre, 20, col, WIN_W / 2.f, yy);
        ventana.draw(txtNombre);
        auto txtScore = crearTexto("Puntaje: " + std::to_string(jugadores[i].puntaje) +
                                "  |  Nivel: " + std::to_string(jugadores[i].nivel),
                                17, Colors::TEXT_MAIN, WIN_W / 2.f, yy + 28.f);
        ventana.draw(txtScore);
        yy += 76.f;
    }

    auto r1 = crearTexto("[Enter / Espacio]  Jugar de nuevo", 19, Colors::TEXT_MAIN,
                        WIN_W / 2.f, 500.f);
    auto r2 = crearTexto("[M / Esc]  Menu Principal", 17, Colors::TEXT_DIM,
                        WIN_W / 2.f, 536.f);
    ventana.draw(r1); ventana.draw(r2);
}

//puntajes tabla
void Game::renderizarTablasPuntajes() {
    sf::RectangleShape overlay({(float)WIN_W, (float)WIN_H});
    overlay.setFillColor(sf::Color(8, 10, 20, 255));
    ventana.draw(overlay);

    auto titulo = crearTexto("TABLA DE PUNTAJES", 30, Colors::GOLD,
                           WIN_W / 2.f, 70.f, sf::Text::Bold);
    ventana.draw(titulo);

    sf::RectangleShape sep({360.f, 2.f});
    sep.setOrigin(180.f, 1.f);
    sep.setFillColor(Colors::GOLD);
    sep.setPosition(WIN_W / 2.f, 102.f);
    ventana.draw(sep);

    const auto& entradas = gestorPuntajes.getEntries();
    if (entradas.empty()) {
        auto none = crearTexto("Sin puntajes aun.", 17, Colors::TEXT_DIM,
                              WIN_W / 2.f, WIN_H / 2.f);
        ventana.draw(none);
    } else {
        float yy = 130.f;
        for (int i = 0; i < (int)entradas.size() && i < 10; i++) {
            sf::Color col = (i == 0) ? Colors::GOLD :
                            (i == 1) ? sf::Color(200,200,200) :
                            (i == 2) ? sf::Color(180,130,70) : Colors::TEXT_MAIN;
            std::string linea = std::to_string(i + 1) + ".  " +
                               entradas[i].name + "   " +
                               std::to_string(entradas[i].score) +
                               " pts  [Lvl " + std::to_string(entradas[i].level) + "]";
            auto txt = crearTexto(linea, 16, col, WIN_W / 2.f, yy);
            ventana.draw(txt);
            yy += 46.f;
        }
    }

    auto back = crearTexto("[Enter / Esc]  Volver", 15, Colors::TEXT_DIM,
                          WIN_W / 2.f, WIN_H - 35.f);
    ventana.draw(back);
}
