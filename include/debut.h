#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <optional>
#include <windows.h>


class Debut {
    public:
        explicit Debut(std::string name, sf::Vector2u windowSize = sf::VideoMode::getDesktopMode().size);
        bool isOpen();
        std::optional <sf::Event> creerEvent();
        void windowClear(sf::Color color = sf::Color::Black);
        void windowDraw(const sf::Drawable& drawable);
        void windowDraws(const std::vector<sf::Drawable>& drawable); //a ameliorer
        void windowDisplay();
        sf::Vector2i getPosMouse();
        sf::Vector2u windowGetSize();
        sf::Vector2f windowGetCenter();
        void windowSetView(const sf::View& view);
        void windowClose();

    private:
        unsigned int nFrames_ = 30;
        sf::RenderWindow window;
        std::string name_;
        sf::Vector2u windowSize_;
};