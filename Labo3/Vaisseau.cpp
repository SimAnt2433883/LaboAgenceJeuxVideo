#include "Vaisseau.h"
#include "Utils.h"
#include <vector>
#include "Ressource.h"
#include <algorithm>

using namespace std;
using std::vector;

Vaisseau::Vaisseau(int valeurMarchande, int attaque, int defense, int vie, int capacite,
	string nom, int niveau, int exp, Faction* faction, Enums::Rang rang)
{
	this->faction = faction;
	this->rang = rang;
	this->valeurMarchande = valeurMarchande;
	this->attaque = attaque + faction->getAttaque() + getAttaqueRang();
	this->defense = defense + faction->getDefense() + getDefenseRang();
	this->vie = vie + faction->getVie() + getVieRang();
	this->capacite = capacite + faction->getCapacite() + getCapaciteRang();
	this->nom = nom;
	this->niveau = niveau + getExpRang();
	this->exp = exp;
	departExplo = 0;
	retourExplo = 0;
	ressourcesNecessaires = unordered_map<Enums::Ressource, int>();
	remplirRessourcesNecessaires();
}


Vaisseau::Vaisseau(Faction* faction, Enums::Rang rang)
{
	this->faction = faction;
	this->rang = rang;
	this->valeurMarchande = 10 + getValeurMarchandeRang();
	this->attaque = faction->getAttaque() + getAttaqueRang();
	this->defense = faction->getDefense() + getDefenseRang();
	this->vie = faction->getVie() + getVieRang();
	this->capacite = faction->getCapacite() + getCapaciteRang();
	nom = "Vaisseau";
	niveau = 1;
	exp = getExpRang();
	departExplo = 0;
	retourExplo = 0;
	ressourcesNecessaires = unordered_map<Enums::Ressource, int>();
	remplirRessourcesNecessaires();
}

void Vaisseau::remplirRessourcesNecessaires() 
{
	for (int i = 1; i < Enums::RESSOURCE_COUNT; i++)
		if (Utils::random(0, 2) == 0)
			ressourcesNecessaires[(Enums::Ressource)i] = Utils::random(2, 5);
		else
			ressourcesNecessaires[(Enums::Ressource)i] = 0;
}

string Vaisseau::getNom() { return nom; }

Vaisseau::~Vaisseau() { }

unordered_map<Enums::Ressource, int> Vaisseau::getRessourcesNecessaires() { return ressourcesNecessaires; }

vector<Ressource> Vaisseau::getLoot()
{
	int nbTours = retourExplo - departExplo;
	vector<Ressource> ressources;
	for (int i = 0; i < Utils::random(2, nbTours + 1); i++) 
	{
		bool uniqueRessource = true;
		int ressourceRandom;
		do
		{
			ressourceRandom = Utils::random(1, Enums::Ressource::RESSOURCE_COUNT);
			uniqueRessource = true;
			for (int j = 0; j < ressources.size(); j++)
				if (ressourceRandom == (int)(ressources[j].getTypeRessource()))
				{
					uniqueRessource = false;
					break;
				}

		} while (!uniqueRessource);
		ressources.push_back(Ressource((Enums::Ressource)ressourceRandom, Utils::random(1, 6)));
	}
	return ressources;
}

void Vaisseau::setDepartExplo(int departExplo) { this->departExplo = departExplo; }

int Vaisseau::getDepartExplo() { return departExplo; }

inline int Vaisseau::getValeurMarchandeRang()
{
	return Utils::random(0, ((int)rang * 4) - 3);
}

inline int Vaisseau::getExpRang()
{
	return Utils::random(0, (int)rang * 10);
}

void Vaisseau::setRetourExplo(int retourExplo)
{
	this->retourExplo = retourExplo;
}

int Vaisseau::getRetourExplo() { return retourExplo; }

inline int Vaisseau::getAttaqueRang()
{
	return ((int)rang * 2) - 1 + Utils::random(0, 4);
}

inline int Vaisseau::getDefenseRang()
{
	return ((int)rang * 3) - 2 + Utils::random(0, 4);
}

inline int Vaisseau::getVieRang()
{
	return ((int)rang * 2) - 2 + Utils::random(0, 4);
}

inline int Vaisseau::getCapaciteRang()
{
	return ((int)rang * 3) - 3 + Utils::random(0, 4);
}

int Vaisseau::getAtt() { return attaque; }

int Vaisseau::getDef() { return defense; }

int Vaisseau::getVie() { return vie; }

string Vaisseau::to_string()
{
	return "Attaque: " + std::to_string(attaque) + "\n" +
		"Defense: " + std::to_string(defense) + "\n" +
		"Vie: " + std::to_string(vie) + "\n" +
		"Capacite: " + std::to_string(capacite) + "\n" +
		"Nom: " + nom + "\n" +
		"Niveau: " + std::to_string(niveau) + "\n" +
		"Exp: " + std::to_string(exp) + "\n" +
		"Valeur marchande: " + std::to_string(valeurMarchande) + "\n" +
		"Faction: " + faction->getNom() + "\n" +
		"Rang: " + Enums::rangToString(rang) + "\n";
}
