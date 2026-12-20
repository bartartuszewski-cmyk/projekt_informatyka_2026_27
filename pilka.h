#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"

class Pilka {
private:
    float x, y, vx, vy, radius;
    sf::CircleShape shape;

public:
    Pilka(float px, float py, float pvx, float pvy, float pradius);
    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width);
    bool collidePaddle(const Paletka& p);
    void reset(sf::Vector2f pos, sf::Vector2f vel);
    void draw(sf::RenderTarget& target) const;

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};