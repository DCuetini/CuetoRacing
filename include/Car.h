#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"

enum class CarRole { PLAYER, ENEMY };

class Car 
{
public:
    Car(CarRole role, float x, float y, sf::Color bodyColor, int playerIndex = 0);

    void update(float dt, float speed = 0.f);
    void draw(sf::RenderWindow& window) const;

    sf::FloatRect getBounds() const;
    bool isOffScreen() const;

    float getX() const { return x; }
    float getY() const { return y; }
    void  setX(float nx) { x = nx; syncShapes(); }
    void  setY(float ny) { y = ny; syncShapes(); }
    void  moveX(float dx);

    bool  scored = false;

private:
    CarRole role;
    float   x, y;
    sf::Color bodyColor;

    //formas 
    sf::RectangleShape bodyShape;       //cuerpo
    sf::RectangleShape roofShape;       //techo/cabina
    sf::RectangleShape windshieldFront; //parabrisas delantero
    sf::RectangleShape windshieldBack;  //parabrisas trasero
    sf::RectangleShape bumperFront;
    sf::RectangleShape bumperBack;
    sf::CircleShape    wheels[4];
    sf::CircleShape    wheelRims[4];
    sf::RectangleShape headlights[2];
    sf::RectangleShape taillights[2];

    void buildShapes();
    void syncShapes();
};
