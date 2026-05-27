#include "Car.h"
#include <algorithm>
#include <cmath>

//aclarar un color
static sf::Color lighten(sf::Color c, int amt) {
    return sf::Color(
        std::min(255, (int)c.r + amt),
        std::min(255, (int)c.g + amt),
        std::min(255, (int)c.b + amt),
        c.a
    );
}
static sf::Color darken(sf::Color c, int amt) {
    return sf::Color(
        std::max(0, (int)c.r - amt),
        std::max(0, (int)c.g - amt),
        std::max(0, (int)c.b - amt),
        c.a
    );
}

Car::Car(CarRole role, float x, float y, sf::Color bodyColor, int playerIndex)
    : role(role), x(x), y(y), bodyColor(bodyColor)
{
    buildShapes();
    syncShapes();
}

void Car::buildShapes() {
   
    bodyShape.setSize({CAR_W, CAR_H});
    bodyShape.setOrigin(CAR_W / 2.f, CAR_H / 2.f);
    bodyShape.setFillColor(bodyColor);

    
    roofShape.setSize({CAR_W - 10.f, CAR_H * 0.38f});
    roofShape.setOrigin((CAR_W - 10.f) / 2.f, (CAR_H * 0.38f) / 2.f);
    roofShape.setFillColor(darken(bodyColor, 35));


    windshieldFront.setSize({CAR_W - 16.f, 12.f});
    windshieldFront.setOrigin((CAR_W - 16.f) / 2.f, 6.f);
    windshieldFront.setFillColor(sf::Color(160, 220, 255, 180));

    
    windshieldBack.setSize({CAR_W - 16.f, 10.f});
    windshieldBack.setOrigin((CAR_W - 16.f) / 2.f, 5.f);
    windshieldBack.setFillColor(sf::Color(160, 220, 255, 150));

    
    bumperFront.setSize({CAR_W - 4.f, 8.f});
    bumperFront.setOrigin((CAR_W - 4.f) / 2.f, 4.f);
    bumperFront.setFillColor(darken(bodyColor, 50));

    bumperBack.setSize({CAR_W - 4.f, 8.f});
    bumperBack.setOrigin((CAR_W - 4.f) / 2.f, 4.f);
    bumperBack.setFillColor(darken(bodyColor, 50));

  
    for (int i = 0; i < 4; i++) {
        wheels[i].setRadius(10.f);
        wheels[i].setOrigin(10.f, 10.f);
        wheels[i].setFillColor(sf::Color(25, 25, 35));
        wheels[i].setOutlineThickness(2.f);
        wheels[i].setOutlineColor(sf::Color(60, 65, 80));

        wheelRims[i].setRadius(5.f);
        wheelRims[i].setOrigin(5.f, 5.f);
        wheelRims[i].setFillColor(sf::Color(180, 185, 200));
    }


    for (int i = 0; i < 2; i++) {
        headlights[i].setSize({10.f, 6.f});
        headlights[i].setOrigin(5.f, 3.f);
        headlights[i].setFillColor(sf::Color(255, 248, 200, 230));
    }

    
    for (int i = 0; i < 2; i++) {
        taillights[i].setSize({10.f, 5.f});
        taillights[i].setOrigin(5.f, 2.5f);
        taillights[i].setFillColor(sf::Color(255, 60, 60, 220));
    }
}

void Car::syncShapes() {
    //la y=0 del carro es el centro
    float top    = y - CAR_H / 2.f;
    float bottom = y + CAR_H / 2.f;

    bodyShape.setPosition(x, y);

    
    roofShape.setPosition(x, y - CAR_H * 0.12f);

    
    windshieldFront.setPosition(x, top + 18.f);
    windshieldBack.setPosition(x, bottom - 20.f);

   
    bumperFront.setPosition(x, top + 4.f);
    bumperBack.setPosition(x,  bottom - 4.f);

  
    float wx[4] = { x - CAR_W / 2.f - 4.f,  x + CAR_W / 2.f + 4.f,
                    x - CAR_W / 2.f - 4.f,  x + CAR_W / 2.f + 4.f };
    float wy[4] = { top  + 18.f, top  + 18.f,
                    bottom - 18.f, bottom - 18.f };
    for (int i = 0; i < 4; i++) {
        wheels[i].setPosition(wx[i], wy[i]);
        wheelRims[i].setPosition(wx[i], wy[i]);
    }

    //Faros
    headlights[0].setPosition(x - 12.f, top + 10.f);
    headlights[1].setPosition(x + 12.f, top + 10.f);

    //Luces traseras
    taillights[0].setPosition(x - 12.f, bottom - 8.f);
    taillights[1].setPosition(x + 12.f, bottom - 8.f);
}

void Car::update(float dt, float speed) {
    if (role == CarRole::ENEMY) {
        y += speed * dt;
        syncShapes();
    }
}

void Car::moveX(float dx) {
    x += dx;
    // Limitar a la carretera
    x = std::max(ROAD_LEFT + CAR_W / 2.f, std::min(x, ROAD_RIGHT - CAR_W / 2.f));
    syncShapes();
}

void Car::draw(sf::RenderWindow& window) const {
    // Orden de dibujo ruedas-cuerpo-detalles
    for (int i = 0; i < 4; i++) {
        window.draw(wheels[i]);
        window.draw(wheelRims[i]);
    }
    window.draw(bodyShape);
    window.draw(bumperFront);
    window.draw(bumperBack);
    window.draw(roofShape);
    window.draw(windshieldFront);
    window.draw(windshieldBack);
    for (int i = 0; i < 2; i++) {
        window.draw(headlights[i]);
        window.draw(taillights[i]);
    }
}

sf::FloatRect Car::getBounds() const 
{
    //colision cuerpo
    return bodyShape.getGlobalBounds();
}

bool Car::isOffScreen() const 
{
    return y > WIN_H + CAR_H;
}
