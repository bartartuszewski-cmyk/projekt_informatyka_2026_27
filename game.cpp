#include "Game.h"
#include "GameState.h"
#include <algorithm>
#include <cmath>
#include <iostream>

Game::Game()
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      m_pilka(400.f, 300.f, 4.f, 3.f, 8.f)
{
    for (int y = 0; y < ILOSC_WIERSZY; ++y)
    {
        for (int x = 0; x < ILOSC_KOLUMN; ++x)
        {
            float posX = x * (ROZMIAR_BLOKU_X + PRZERWA);
            float posY = OFFSET_Y + y * (ROZMIAR_BLOKU_Y + PRZERWA);
            int L = (y < 1) ? 3 : (y < 3) ? 2
                                          : 1;

            m_bloki.emplace_back(
                sf::Vector2f{posX, posY},
                sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y},
                L);
        }
    }
}

void Game::update()
{
    if (m_isGameOver)
    {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH);
    if (m_pilka.collidePaddle(m_paletka))
    {
        std::cout << "HIT PADDLE\n";
    }

    for (auto it = m_bloki.begin(); it != m_bloki.end(); ++it)
    {
        if (it->isDestroyed())
        {
            continue;
        }

        sf::FloatRect bounds = it->getGlobalBounds();
        float closestX = std::clamp(m_pilka.getX(), bounds.position.x, bounds.position.x + bounds.size.x);
        float closestY = std::clamp(m_pilka.getY(), bounds.position.y, bounds.position.y + bounds.size.y);

        float dx = m_pilka.getX() - closestX;
        float dy = m_pilka.getY() - closestY;
        float r = m_pilka.getRadius();

        if ((dx * dx + dy * dy) <= (r * r))
        {
            it->trafienie();

            if (std::abs(dx) > std::abs(dy))
            {
                m_pilka.bounceX();
            }
            else
            {
                m_pilka.bounceY();
            }

            if (it->isDestroyed())
            {
                m_bloki.erase(it);
            }
            break;
        }
    }

    if (m_bloki.empty())
    {
        m_isWin = true;
        return;
    }

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT)
    {
        std::cout << "MISS! KONIEC GRY\n";
        m_isGameOver = true;
        return;
    }

    ++m_frameCount;
    if (m_frameCount % 15 == 0)
    {
        std::cout << "x=" << m_pilka.getX()
                  << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx()
                  << " vy=" << m_pilka.getVy() << std::endl;
    }
}

void Game::render(sf::RenderTarget &target)
{
    for (const auto &blok : m_bloki)
    {
        blok.draw(target);
    }

    m_paletka.draw(target);
    m_pilka.draw(target);
}

bool Game::save(const std::string &filename)
{
    GameState state;
    state.capture(m_paletka, m_pilka, m_bloki);
    return state.saveToFile(filename);
}

bool Game::load(const std::string &filename)
{
    GameState state;
    if (!state.loadFromFile(filename))
    {
        return false;
    }
    state.apply(m_paletka, m_pilka, m_bloki, {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y});
    m_isGameOver = false;
    m_isWin = false;
    return true;
}