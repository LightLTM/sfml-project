#include "debut.h"
#include "Graphique.h"


Debut::Debut(std::string name, sf::Vector2u windowSize) :
window(sf::VideoMode(windowSize), name), name_(name), windowSize_(windowSize) {

    window.setFramerateLimit(nFrames_);
    clock_.start();
}

bool Debut::isOpen() {
    bool ret = false;
    return window.isOpen() ? ret = true : ret = false;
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
void Debut::windowDraw(const std::vector<sf::Drawable>& drawable) {
    for (const auto& element : drawable) {
        windowDraw(element);
    }
}
void Debut::windowDraw(const Graphique& graph) {
    windowDraw(graph.getXAxis());
	windowDraw(graph.getYAxis());
    for (const auto courbe : graph.courbes_) {
        for (const auto& ligne : courbe.getCourbe()) {
        windowDraw(ligne);
        }
    }
    for (const auto& graduation : graph.getaxeXGraduation()) {
        windowDraw(graduation);
    }
    for (const auto& graduation : graph.getaxeYGraduation()) {
        windowDraw(graduation);
    }
    
}

void Debut::windowDisplay() {
    window.display();
}

sf::Vector2f Debut::windowGetSize() {
    //return window.getSize();
    return static_cast<sf::Vector2f>(window.getSize());
}

sf::Vector2f Debut::windowGetCenter() {
    return static_cast<sf::Vector2f>(window.getSize())/2.f;
}

void Debut::windowSetView(const sf::View& view) {
    window.setView(view);
}

void Debut::windowClose() {
    window.close();
}

int32_t Debut::getTime() {
    return clock_.getElapsedTime().asMilliseconds();
}

void Debut::restartClock() {
    clock_.restart();
}