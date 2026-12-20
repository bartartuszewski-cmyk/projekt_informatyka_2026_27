#include "Pilka.h"
#include <iostream>

Pilka::Pilka(float px, float py, float pvx, float pvy, float pradius)
    : x(px), y(py), vx(pvx), vy(pvy), radius(pradius) {
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width) {
    if (x - radius <= 0.f) {
        x = radius;
        bounceX();
        shape.setPosition({x, y});
        std::cout << "WALL BOUNCE (LEFT)\n";
    } else if (x + radius >= width) {
        x = width - radius;
        bounceX();
        shape.setPosition({x, y});
        std::cout << "WALL BOUNCE (RIGHT)\n";
    }

    if (y - radius <= 0.f) {
        y = radius;
        bounceY();
        shape.setPosition({x, y});
        std::cout << "WALL BOUNCE (TOP)\n";
    }
}

bool Pilka::collidePaddle(const Paletka& p) {
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();

    float topEdge = palY - palH / 2.f;
    bool osX = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
    bool osY = ((y + radius) >= topEdge) && ((y - radius) < topEdge);

    if (osX && osY) {
        vy = -vy;
        y = topEdge - radius;
        shape.setPosition({x, y});
        return true;
    }

    return false;
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}

void Pilka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}