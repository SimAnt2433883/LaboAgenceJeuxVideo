#pragma once
#include <string>
#include "Faction.h"
#include "Enums.h"
#include <vector>
#include "Ressource.h"
#include <unordered_map>

using namespace std;
using std::vector;
using std::string;

class Vaisseau
{
protected:
	Faction* faction;
	int valeurMarchande;
	int attaque;
	int defense;
	int vie;
	int capacite;
	string nom;
	int niveau;
	int exp;
	Enums::Rang rang;
	int departExplo;
	int retourExplo;
	unordered_map<Enums::Ressource, int> ressourcesNecessaires;

	int getAttaqueRang();
	int getDefenseRang();
	int getVieRang();
	int getCapaciteRang();
	int getValeurMarchandeRang();
	int getExpRang();
	void remplirRessourcesNecessaires();

public:
	Vaisseau(int valeurMarchande, int attaque, int defense, int vie, int capacite, string nom, int niveau, int exp, Faction* faction, Enums::Rang rang);
	Vaisseau(Faction* faction, Enums::Rang rang);
	virtual ~Vaisseau();

	unordered_map<Enums::Ressource, int> getRessourcesNecessaires();
	vector<Ressource> getLoot();
	void setDepartExplo(int departExplo);
	int getDepartExplo();
	void setRetourExplo(int retourExplo);
	int getRetourExplo();
	int getAtt();
	int getDef();
	int getVie();
	string getNom();
	virtual string to_string();
};