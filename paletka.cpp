#include "Paletka.h"

Paletka::Paletka(float px, float py, float pszerokosc, float pwysokosc, float pvx)
    : x(px), y(py), szerokosc(pszerokosc), wysokosc(pwysokosc), vx(pvx) {
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Cyan);
}

void Paletka::moveLeft() {
    x -= vx;
    shape.setPosition({x, y});
}

void Paletka::moveRight() {
    x += vx;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    float halfW = szerokosc / 2.f;
    if (x - halfW < 0.f) {
        x = halfW;
        shape.setPosition({x, y});
    } else if (x + halfW > width) {
        x = width - halfW;
        shape.setPosition({x, y});
    }
}

void Paletka::setPosition(sf::Vector2f pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}