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
	1-implementer la loop pour rajouter plusieurs equations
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
	vector<float> max;
	vector<float> maxYAbsVal;
	//std:: cout << Elem::operation<< Elem::parenthese<< Elem::nombre<< Elem::fonction<< Elem::variable<< Elem::wrong << '\n';
	
	//trouver maxX et le vector<Elem> equationInit
	max.push_back(trouverEquation(equationInit));

	//obtenir les valeurs (x,y) + maxYAbsVal
	vectorPts.push_back(creerPts(equationInit, max[0]));
	maxYAbsVal.push_back(std::abs(std::min_element(vectorPts[0].begin(), vectorPts[0].end(), [](const auto& a, const auto& b) {
		return std::abs(a.second) > std::abs(b.second);})->second));
	

	Debut debut("graphical calculator");

	Graphique graph(debut.windowGetSize());
	graph.ajouterCourbe(vectorPts[0], maxYAbsVal[0], max[0]);

	/*std::cout << lignes.getLignes().size() << '\n';
	std::cout << lignes[0].getVertexCount() << '\n';
	for (auto& ligne : lignes.getLignes()) {
		for (auto pts : ligne) {
			std::cout << '(' << pts.position.x << ", " << pts.position.y << ")\n";
		}
	}*/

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

						graph.resize(debut.windowGetSize(), vectorPts, maxYAbsVal, max);

			}
			if (const auto* mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>()) {
				if (mouseButtonPressed->button == sf::Mouse::Button::Left) {
					std::cout << '(' << debut.getPosMouse().x << ", " << debut.getPosMouse().y << ")\n";
				}
			}
		}
		// clear
		debut.windowClear();

		//a chaque frame
		debut.windowDraw(graph);

		
		//drawing
		debut.windowDisplay();
	}
}