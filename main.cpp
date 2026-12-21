#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include "Game.h"
#include "Menu.h"

enum class GameStateMode { Menu, Playing, Scores, Exiting };

int loadWins() {
    std::ifstream file("wyniki.txt");
    int wins = 0;
    if (file.is_open()) {
        file >> wins;
    }
    return wins;
}

void saveWins(int wins) {
    std::ofstream file("wyniki.txt");
    if (file.is_open()) {
        file << wins;
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
    }

    int wins = loadWins();

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    GameStateMode currentState = GameStateMode::Menu;
    sf::Clock deltaClock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameStateMode::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.moveUp();
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.moveDown();
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        int selected = menu.getSelectedItem();
                        if (selected == 0) {
                            game = Game();
                            currentState = GameStateMode::Playing;
                        } else if (selected == 1) {
                            if (game.load("zapis.txt")) {
                                currentState = GameStateMode::Playing;
                            } else {
                                std::cout << "Blad wczytywania zapisu!\n";
                            }
                        } else if (selected == 2) {
                            currentState = GameStateMode::Scores;
                        } else if (selected == 3) {
                            currentState = GameStateMode::Exiting;
                            window.close();
                        }
                    }
                } else if (currentState == GameStateMode::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = GameStateMode::Menu;
                    } else if (keyPressed->scancode == sf::Keyboard::Scancode::Z) {
                        if (game.save("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                        }
                    }
                } else if (currentState == GameStateMode::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = GameStateMode::Menu;
                    }
                }
            }
        }
        
        if (currentState == GameStateMode::Playing) {
            game.update();
            if (game.isWin()) {
                ++wins;
                saveWins(wins);
                std::cout << "WYGRANA!\n";
                currentState = GameStateMode::Menu;
            } else if (game.isGameOver()) {
                currentState = GameStateMode::Menu;
            }
        }

        window.clear(sf::Color::Black);
        if (currentState == GameStateMode::Menu) {
            menu.draw(window);
        } else if (currentState == GameStateMode::Playing) {
            game.render(window);
        } else if (currentState == GameStateMode::Scores) {
            sf::Text text(font, "Wygrane gry: " + std::to_string(wins), 36);
            text.setFillColor(sf::Color::White);
            text.setPosition({260.f, 250.f});
            window.draw(text);
        }
        window.display();
    }

    return 0;
}