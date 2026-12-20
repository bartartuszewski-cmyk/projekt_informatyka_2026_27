#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Menu {
private:
    static constexpr int MAX_LICZBA_POZIOMOW = 4;
    int selectedItem = 0;
    sf::Font font;
    std::vector<sf::Text> menuItems;

public:
    Menu(float width, float height);
    void moveUp();
    void moveDown();
    int getSelectedItem() const { return selectedItem; }
    void draw(sf::RenderTarget& target) const;
};