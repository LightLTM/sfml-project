#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <optional>


class Debut {
    public:
        explicit Debut(std::string str, sf::Vector2u sizeFoo = sf::VideoMode::getDesktopMode().size);
        bool isOpen();
        std::optional <sf::Event> creerEvent();
        void windowClear(sf::Color color = sf::Color::Black);
        void windowDraw(const sf::Drawable& drawable);
        void windowDraws(const std::vector<sf::Drawable>& drawable);
        void windowDisplay();
        sf::Vector2i getPosMouse();
        sf::Vector2u windowGetSize();
        void windowSetView(const sf::View& view);
        void windowClose();

    private:
        unsigned int nFrames = 30;
        sf::VideoMode videoMode;
        sf::RenderWindow window;
};
