#pragma once
#include <vector>
#include "Vaisseau.h"
#include <unordered_map>

using namespace std;
using std::vector;

class Station
{
private:
	int platinumDisponible;
	int vieStation;
	vector<Vaisseau> vecVaisseau;
	int tour;
	int getNbVaisseauxDispos();
	unordered_map<Enums::Ressource, int> ressources;
	int getNbRessources();
	vector<Vaisseau> vaisseauxAchetables;
	int maxVaisseaux;
	string getInfoRessources();

public:
	Station();
	~Station();
	vector<Vaisseau> getVaisseauDispo();
	void afficherInfo();
	void afficherVaisseauxDispos();
	void init();
	void passerTour();
	void envoyerVaisseau();
	void ajouterVaisseau(Vaisseau vaisseau);
	void acheterVaisseau();
	string to_string();
};

