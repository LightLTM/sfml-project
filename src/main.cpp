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
	1-bien mettre la valeur de x
	2-mettre abs(x), tan(x), sqrt(x), exp(x)
	3-regler le fuck up de sin(x)/cos(x)
	4-regler le resize problem des pts
	5-mettre le text sur la fenetre et pas le terminal (creer la classe button ig)
	7-implementer lecriture exponentielle (1e06)
	8-clean up le goyslop dans calculs.cpp
*/

int main() {
	vector<Elem> equationInit;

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
	
	ajouterMult(equationInit); 
	
	std::cout << "Voici l'equation : ";
	printEq(equationInit);

	float max; //marche pas si cest pas un nbr, a switch pour utiliser sf::Event et prendre input keyboard
	while (true) {
		std::cout << "Entrez la valeur max: ";
		if(!(std::cin >> max)) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			continue;
		}
		break;
	}

	vector<std::pair<float,float>> pts = creerPts(equationInit, max);
	/*for (auto& p : pts) {
		std::cout << '(' << p.first << ", " << p.second << ")\n";
	}*/
	float maxYAbsVal = std::abs(std::min_element(pts.begin(), pts.end(), [](const auto& a, const auto& b) {
		return std::abs(a.second) > std::abs(b.second);})->second);
	


	Debut debut("graphical calculator");
	
	float graphSizeRatio = 0.75f;
	sf::Vector2f size = {debut.windowGetSize().x*graphSizeRatio, debut.windowGetSize().y};
	sf::Vector2f centre = {debut.windowGetSize().x*(1-graphSizeRatio/2.f), debut.windowGetSize().y*0.5f};
	Graphique graph(size, centre);

	float minXGraph = centre.x - size.x/2.f;
	float maxXGraph = centre.x + size.x/2.f;
	float minYGraph = centre.y + size.y/2.f; //le min en y est en haut de lecran
	float maxYGraph = centre.y - size.y/2.f;
	
	Lignes lignes;
	lignes.ajouterLigne();
	lignes.ajouterPts(lignes[0], trouverCoord(pts[0].second, 0, maxYAbsVal, minXGraph, maxXGraph, minYGraph, maxYGraph)); //ajouter premier elem
	float step = (max*2)/(nPts-1);

	for (size_t i = 1; i < pts.size(); i++) {
		auto coord = trouverCoord(pts[i].second, i, maxYAbsVal, minXGraph, maxXGraph, minYGraph, maxYGraph);

		if (pts[i].first - pts[i-1].first > 1.5*step) { //ne pas mettre le 1.5 cause des discontinuites
			lignes.ajouterLigne();
		}

		lignes.ajouterPts(lignes.back(), coord);
	}

	std::cout << lignes.getLignes().size() << '\n';
	std::cout << lignes[0].getVertexCount() << '\n';
	for (auto& ligne : lignes.getLignes()) {
		for (auto pts : ligne) {
			std::cout << '(' << pts.position.x << ", " << pts.position.y << ")\n";
		}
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

						size = {debut.windowGetSize().x*graphSizeRatio, debut.windowGetSize().y};
						centre = {debut.windowGetSize().x*(1-graphSizeRatio/2.f), debut.windowGetSize().y*0.5f};
						graph.resize(size, centre);

			}
		}
		// clear
		debut.windowClear();

		//a chaque frame
		debut.windowDraw(graph.getXAxis());
		debut.windowDraw(graph.getYAxis());
		for (const auto& ligne : lignes.getLignes()) {
			debut.windowDraw(ligne);
		}

		

		//drawing
		debut.windowDisplay();
	}
}