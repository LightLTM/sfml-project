#include "debut.h"
#include "calculs.h"
#include "elem.h"
#include <iostream>
#include <limits>
//shift + f5 pour build, f5 pour run

int main() {
	vector<Elem> equationInit;
	std::numeric_limits<float>::epsilon;
	int a = 0;

	while (true) {
		equationInit.clear();
		if (!getInput(equationInit)) {
			std::cerr << "Erreur dans l'equation (caractère invalide)\n";
			continue; 
		}
		if (!verifierLogique(equationInit)) {
			std::cerr << "Erreur de logique\n";
			continue; 
		} 
		break;
	} 
	ajouterMult(equationInit); //print lequation de base puis demander min/max
	
	std::cout << "Voici l'equation : ";
	printEq(equationInit);

	float min, max;
	while (true) {
		std::cout << "Entrez les valeurs min et max:\nmin: ";
		if(!(std::cin >> min)) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max());
			continue;
		}
		std::cout << "max: ";
		if(!(std::cin >> max)) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max());
			continue;
		}
		break;
	}

	vector<std::pair<float,float>> pts = creerPts(equationInit, min, max);
	for (auto& p : pts) {
		std::cout << '(' << p.first << ", " << p.second << ")\n";
	}
	//test(equationInit);


	Debut debut("graphical calculator");
	

	while (debut.isOpen()) {

		while (const std::optional <sf::Event> event = debut.creerEvent()) {

			if (event->is<sf::Event::Closed>()) {
				debut.windowClose();
			}
			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {

				if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
					debut.windowClose();
				}
			}
			if (const auto* resized = event->getIf<sf::Event::Resized>()) {
						// update the view to the new size of the window
						sf::FloatRect visibleArea({0.f, 0.f}, sf::Vector2f(resized->size));
						debut.windowSetView(sf::View(visibleArea));
			}
		}
		
		//a chaque frame

		// clear
		debut.windowClear(sf::Color::Black);
		

		//drawing

		debut.windowDisplay();
	}
}