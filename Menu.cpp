#include "Menu.h"

Menu::Menu(float width, float height) {
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {}

    const char* labels[MAX_LICZBA_POZIOMOW] = {
        "Nowa gra",
        "Wczytaj gre",
        "Wyniki",
        "Wyjscie"
    };

    for (int i = 0; i < MAX_LICZBA_POZIOMOW; ++i) {
        sf::Text text(font, labels[i], 32);
        text.setFillColor(i == 0 ? sf::Color::Red : sf::Color::White);
        text.setPosition({width / 2.f - 80.f, height / (MAX_LICZBA_POZIOMOW + 1.f) * (i + 1)});
        menuItems.push_back(text);
    }
}

void Menu::moveUp() {
    if (selectedItem > 0) {
        menuItems[selectedItem].setFillColor(sf::Color::White);
        --selectedItem;
        menuItems[selectedItem].setFillColor(sf::Color::Red);
    }
}

void Menu::moveDown() {
    if (selectedItem + 1 < MAX_LICZBA_POZIOMOW) {
        menuItems[selectedItem].setFillColor(sf::Color::White);
        ++selectedItem;
        menuItems[selectedItem].setFillColor(sf::Color::Red);
    }
}

void Menu::draw(sf::RenderTarget& target) const {
    for (const auto& item : menuItems) {
        target.draw(item);
    }
}