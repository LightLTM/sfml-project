#include "graphique.h"
#include "calculs.h"
#include <utility>
using std::vector;

GraphBounds::GraphBounds(const sf::Vector2f& size, const sf::Vector2f& centre) {
    minXGraph = centre.x - size.x/2.f;
	maxXGraph = centre.x + size.x/2.f;
	minYGraph = centre.y + size.y/2.f; //le min en y est en haut de lecran
	maxYGraph = centre.y - size.y/2.f;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\\

Courbe::Courbe(size_t index) {
    switch(index % 3) {
        case(0):
            couleur_ = sf::Color::Red;
            break;
        case(1):
            couleur_ = sf::Color::Blue;
            break;
        case(2):
            couleur_ = sf::Color::Green;
            break;
    }
}

void Courbe::ajouterCourbe() {
    courbe_.push_back(sf::VertexArray(sf::PrimitiveType::LineStrip));
}

void Courbe::ajouterPts(const sf::Vector2f& coord) {
    courbe_.back().append(sf::Vertex{coord, couleur_});
}

const vector<sf::VertexArray>& Courbe::getCourbe() const {
    return courbe_;
}

sf::VertexArray& Courbe::back() {
    return courbe_.back();
}

size_t Courbe::size() {
    return courbe_.size();
}

void Courbe::clear() {
    courbe_.clear();
}

sf::VertexArray& Courbe::operator[](size_t index) {
    return courbe_[index];
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\\

Graphique::Graphique(const sf::Vector2f& windowSize, const sf::Font& fontGraduation): 
size_(windowSize.x*GRAPHSIZERATIO, windowSize.y), centre_(windowSize.x*(1-GRAPHSIZERATIO/2.f), windowSize.y*0.5f),
xAxis_({size_.x, 2.f}), yAxis_({2.f, size_.y}), graphBounds_(size_, centre_), nCourbes_(0), fontGraduation_(fontGraduation) {

    mettreAJourAxes(centre_);
    courbes_.reserve(2);

    axeXGraduation_.reserve(8);
    axeYGraduation_.reserve(6);
    for (size_t i = 0; i < 8; i++) {
        if (i < 6) {
            axeYGraduation_.emplace_back(sf::Text(fontGraduation_));
        }
        axeXGraduation_.emplace_back(sf::Text(fontGraduation_));
    }
}

void Graphique::ajouterCourbe(const vector<std::pair<float,float>>& pts, size_t j) {
    while (courbes_.size() <= j) {
        courbes_.emplace_back(nCourbes_);
        nCourbes_++;
    }
    if (courbes_[j].size() == 0) courbes_[j].ajouterCourbe();

    courbes_[j].ajouterPts(trouverCoord(pts[0], getGraphBounds(), maxXAbs_, maxYAbs_)); //ajouter premier elem
	float step = (maxXAbs_*2)/(nPts-1);

	for (size_t i = 1; i < pts.size(); i++) {
		auto coord = trouverCoord(pts[i], getGraphBounds(), maxXAbs_, maxYAbs_);

		if (pts[i].first - pts[i-1].first > 1.5*step) { //ne pas mettre le 1.5 cause des discontinuites
			courbes_[j].ajouterCourbe();
		}

		courbes_[j].ajouterPts(coord);
	}
}
void Graphique::ajouterCourbe(const vector<std::pair<float,float>>& pts) {
    for (size_t i = 0; i < courbes_.size(); i++) {
        if (courbes_[i].size() == 0) {
            ajouterCourbe(pts, i);
            return;
        }
    }
    ajouterCourbe(pts, nCourbes_); //ajoute automatiquement une courbe a la fin ou au premier spot vide
}

void Graphique::mettreAJourAxes(const sf::Vector2f& centre) {
    xAxis_.setOrigin(xAxis_.getSize() / 2.f);
    xAxis_.setPosition(centre);

    yAxis_.setOrigin(yAxis_.getSize() / 2.f);
    yAxis_.setPosition(centre);
}

void Graphique::resize(const sf::Vector2f& windowSize, const vector<vector<std::pair<float,float>>>& vecPts) {
    size_ = {windowSize.x*GRAPHSIZERATIO, windowSize.y};
	centre_ = {windowSize.x*(1-GRAPHSIZERATIO/2.f), windowSize.y*0.5f};

    //axes
    xAxis_.setSize({size_.x, 2.f});
    yAxis_.setSize({2.f, size_.y});
    mettreAJourAxes(centre_);
    graphBounds_ = GraphBounds(size_, centre_); //a voir si besoin de operator=

    //courbe
    for (size_t i = 0; i < std::min(courbes_.size(), vecPts.size()); i++) {
        courbes_[i].clear();
        ajouterCourbe(vecPts[i], i);
    }

    //graduations
    setGraduationPos();
}

void Graphique::setGraduationValues() {
    float ceillingX = getCeilling(maxXAbs_);
    float ceillingY = getCeilling(maxYAbs_);

    creerText(axeXGraduation_[0], ceillingX);
    creerText(axeXGraduation_[1], -1*ceillingX);
    creerText(axeYGraduation_[0], ceillingY);
    creerText(axeYGraduation_[1], -1*ceillingY);
}

void Graphique::setGraduationPos() { 
    axeXGraduation_[0].setPosition({centre_.x + size_.x/2 - axeXGraduation_[0].getGlobalBounds().size.x - 5, 
        centre_.y + axeXGraduation_[0].getGlobalBounds().size.y});
    axeXGraduation_[1].setPosition({centre_.x - size_.x/2, centre_.y + axeXGraduation_[0].getGlobalBounds().size.y});

}

const sf::RectangleShape& Graphique::getXAxis() const {
    return xAxis_;
}

const sf::RectangleShape& Graphique::getYAxis() const {
    return yAxis_;
}

const GraphBounds& Graphique::getGraphBounds() const {
    return graphBounds_;
}

const size_t Graphique::getNCourbes() const {
    return nCourbes_;
}

/*const vector<vector<std::pair<float,float>>>& Graphique::getVectorPts() const {
    return vectorPts_;
}*/

const float Graphique::getMaxXAbs() const {
    return maxXAbs_;
}

const float Graphique::getMaxYAbs() const {
    return maxYAbs_;
}

const vector<sf::Text>& Graphique::getaxeXGraduation() const {
    return axeXGraduation_;
}

const vector<sf::Text>& Graphique::getaxeYGraduation() const {
    return axeYGraduation_;
}

void Graphique::setMaxXAbs(float x) {
    maxXAbs_ = x;
}

void Graphique::setMaxYAbs(float y) {
    maxYAbs_ = y;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\\

float getCeilling(float x) {
    //10^exposant = base
    int exposant = static_cast<int>(std::floor(std::log10(x)));
    float base = std::pow(10.f, static_cast<float>(exposant));

    // Valeur normalisée dans [1, 10[
    float norm = x / base;

    // Choix d'un pas propre : 0.5*base, 1*base, 2*base ou 5*base
    float pas = 0.f;
    if (norm <= 2.f) {
        pas = 0.5f * base; 
    } else if (norm <= 5.f) {
        pas = 1.f * base;
    } else {
        pas = 2.f * base;
    }

    return std::ceil(x / pas) * pas;
}

sf::Vector2f trouverCoord(const std::pair<float,float>& pts, const GraphBounds& graphBounds, float maxXAbs, float maxYAbs) {
    sf::Vector2f sol;
    float ceillingX = getCeilling(maxXAbs);
    float ceillingY = getCeilling(maxYAbs);

    float cst = 1.2; //permet de montrer tt la fonction sans quelle prenne tt lespace, a enlever apres implementer le zooming
    sol.x = 
        graphBounds.minXGraph - ((graphBounds.minXGraph - graphBounds.maxXGraph) * (pts.first + ceillingX)/(2*ceillingX));
    sol.y = 
        graphBounds.minYGraph - ((graphBounds.minYGraph - graphBounds.maxYGraph) * (pts.second + ceillingY*cst)/(2*ceillingY*cst));
    
    return sol;
}

void creerText(sf::Text& text, float value) {
    text.setString(to_string(value));
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::White);
    text.setOrigin({text.getOrigin().x, text.getGlobalBounds().getCenter().y}); //origine a gauche au centre
}