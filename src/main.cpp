#include "calculs.h"
#include "const.h"
#include "debut.h"
#include "elem.h"
#include "graphique.h"

#include <iostream>
#include <limits>
#include <algorithm>
#include <cmath>
//shift + f5 pour build, f5 pour run

/*a implementer
	1-mettre les valeurs en y pour la graduation et changer les grduations pour avoir un ratio constant 
	aka si maxX = 10, maxY = 5 ou wtv
	2.1-faire en sorte que les npts sont utilises pour des vrais valeurs et non des valeurs non existantes (modifier creerPts())
	2.5-mettre le numeration des axes
	3-regler le fuck up de tan(x) et sin(x)/cos(x)
	4-regler le resize problem des pts
	5-mettre le text sur la fenetre et pas le terminal (creer la classe button ig)
	6-implementer lecriture exponentielle (1e06)
	7-clean up le goyslop dans calculs.cpp
	8-implementer le zoom...
*/
/*
pour push:
verifier:git status
git add .
git commit -m "ton message"
git push -u origin main
*/


int main() {
	vector<Elem> equationInit;
	vector<vector<std::pair<float,float>>> vectorPts;
	
	float max = getMaxX(); //enlever max et maxYAbsVal quand je peux ecrire les fonctions dans la fenetre

	
	sf::Font fontGraduation;
	if (!fontGraduation.openFromFile("Cantarell-Regular.ttf")) {
		std::cerr << "Erreur dans le fichier de font.";
		return -1;
	}

	string rep = "o";
	while (rep == "o") {
		//trouver vector<Elem> equationInit
		trouverEquation(equationInit);

		//obtenir les valeurs (x,y)
		vectorPts.push_back(creerPts(equationInit, max));

		std::cout << "Voulez-vous rentrer une autre fonction('o' pour oui): ";
		std::cin >> rep;
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	float maxYAbsVal = getMaxY(vectorPts);

	Debut debut("graphical calculator");


	Graphique graph(debut.windowGetSize(), fontGraduation);
	graph.setMaxXAbs(max);
	graph.setMaxYAbs(maxYAbsVal);
	graph.setGraduationValues();
	graph.setGraduationPos();
	//graph.vectorPts_ = vectorPts;

	for (size_t i = 0; i < vectorPts.size(); i++) {
		graph.ajouterCourbe(vectorPts[i]);
	}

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

						graph.resize(debut.windowGetSize(), vectorPts);

			}
		}
		// clear
		debut.windowClear();

		//a chaque frame
		debut.windowDraw(graph);

		
		//display
		debut.windowDisplay();
	}
}