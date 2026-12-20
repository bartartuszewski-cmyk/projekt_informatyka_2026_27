#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x, y, szerokosc, wysokosc, vx;
    sf::RectangleShape shape;

public:
    Paletka(float px, float py, float pszerokosc, float pwysokosc, float pvx);
    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void setPosition(sf::Vector2f pos);
    void draw(sf::RenderTarget& target) const;

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};