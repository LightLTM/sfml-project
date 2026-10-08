#include "debut.h"

Debut::Debut(std::string str, sf::Vector2u sizeFoo) {
    videoMode = sf::VideoMode(sizeFoo);
    window = sf::RenderWindow(videoMode, str);
    window.setFramerateLimit(nFrames);
}

bool Debut::isOpen() {
    bool ret = false;
    window.isOpen() ? ret = true : ret = false;
    return ret;
}

std::optional <sf::Event> Debut::creerEvent() {
    return window.pollEvent();
}

sf::Vector2i Debut::getPosMouse() {
    return sf::Mouse::getPosition(window);
}

void Debut::windowClear(sf::Color color) {
    window.clear(color);
}

void Debut::windowDraw(const sf::Drawable& drawable) {
    window.draw(drawable);
}

void Debut::windowDraws(const std::vector<sf::Drawable>& drawable) {
    for (const auto& element : drawable) {
        windowDraw(element);
    }
}

void Debut::windowDisplay() {
    window.display();
}

sf::Vector2u Debut::windowGetSize() {
    return window.getSize();
}

void Debut::windowSetView(const sf::View& view) {
    window.setView(view);
}

void Debut::windowClose() {
    window.close();
}
