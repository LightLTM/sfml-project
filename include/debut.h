#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <optional>
#include <windows.h>

class Graphique;

class Debut {
    public:
        explicit Debut(std::string name, sf::Vector2u windowSize = sf::VideoMode::getDesktopMode().size);
        bool isOpen();
        std::optional <sf::Event> creerEvent();
        void windowClear(sf::Color color = sf::Color::Black);
        void windowDraw(const sf::Drawable& drawable);
        void windowDraw(const std::vector<sf::Drawable>& drawable); //a corriger
        void windowDraw(const Graphique& graph);
        void windowDisplay();
        sf::Vector2i getPosMouse();
        sf::Vector2f windowGetSize();
        sf::Vector2f windowGetCenter();
        void windowSetView(const sf::View& view);
        void windowClose();
        int32_t getTime();
        void restartClock();

        const unsigned int nFrames_ = 30;
    private:
        sf::RenderWindow window;
        std::string name_;
        sf::Vector2u windowSize_;
        sf::Clock clock_;
};