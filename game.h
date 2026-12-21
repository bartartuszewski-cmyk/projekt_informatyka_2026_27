#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float PRZERWA = 2.f;
    static constexpr float OFFSET_Y = 50.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    int m_frameCount = 0;
    bool m_isGameOver = false;
    bool m_isWin = false;

public:
    Game();
    void update();
    void render(sf::RenderTarget& target);
    bool save(const std::string& filename);
    bool load(const std::string& filename);
    bool isGameOver() const { return m_isGameOver; }
    bool isWin() const { return m_isWin; }
};