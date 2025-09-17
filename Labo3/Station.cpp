#include "Station.h"
#include "FactoryVaisseau.h"
#include <vector>
#include "Utils.h"
#include "conio.h"
#include <string>
#include <unordered_map>
#include "Ressource.h"

using namespace std;
using std::string;

Station::Station()
{
	// comme un dictionnaire
	ressources = unordered_map<Enums::Ressource, int>();
	for (int i = 0; i < Enums::Ressource::RESSOURCE_COUNT; i++)
		ressources[(Enums::Ressource)i] = 0;

	vaisseauxAchetables = vector<Vaisseau>();
	maxVaisseaux = Utils::random(2, 4);

	for (int i = 0; i < maxVaisseaux; i++)
		vaisseauxAchetables.push_back(FactoryVaisseau::getRandomVaisseau());

	tour = 1;
	init();
}

Station::~Station() {}

vector<Vaisseau> Station::getVaisseauDispo() { return vecVaisseau; }

void Station::afficherInfo()
{
	Utils::print(this->to_string());
	Utils::attendreEntree();
}

void Station::afficherVaisseauxDispos()
{
	if (getNbVaisseauxDispos() > 0)
	{
		string titre = std::to_string(getNbVaisseauxDispos()) + " vaisseaux disponibles: ";
		Utils::print(titre);
	}

	if (getNbVaisseauxDispos() > 0)
	{
		for (Vaisseau vaisseau : vecVaisseau)
			if (vaisseau.getDepartExplo() == 0 && vaisseau.getRetourExplo() == 0)
				Utils::print(vaisseau.getNom());
	}
	else
		Utils::print("Aucun vaisseau disponible!");
	Utils::attendreEntree();
}

void Station::ajouterVaisseau(Vaisseau vaisseau) { vecVaisseau.push_back(vaisseau); }

void Station::init()
{
	for (int i = 0; i < 3; i++)
		vecVaisseau.push_back(FactoryVaisseau::getRandomVaisseau());
}

void Station::acheterVaisseau()
{
	if (vaisseauxAchetables.size() > 0)
	{
		bool valide = true;
		bool assezRessources = true;
		int vaisseauChoisi;

		do
		{
			Utils::print(getInfoRessources());

			if (!valide)
				Utils::print("ENTREZ UN NOMBRE VALIDE");
			else if (!assezRessources)
				Utils::print("PAS ASSEZ DE RESSOURCES POUR ACHETER CE VAISSEAU");
			else
				Utils::print("Choisissez un vaisseau a acheter:");

			for (int i = 0; i < vaisseauxAchetables.size(); i++)
			{
				Vaisseau vaisseau = vaisseauxAchetables[i];
				string texte = "(" + std::to_string(i + 1) + ") " + vaisseau.getNom();
				Utils::print(texte);
				int compte = 0;
				for (int j = 0; j < vaisseau.getRessourcesNecessaires().size(); j++)
					if (vaisseau.getRessourcesNecessaires()[(Enums::Ressource)j] != 0)
					{
						compte++;
						string info = "\t" + std::to_string(vaisseau.getRessourcesNecessaires()[(Enums::Ressource)j]) + " " + Enums::ressourceToString((Enums::Ressource)j);
						Utils::print(info);
					}
				if (compte == 0)
					Utils::print("\tGratuit!");
			}

			Utils::print("(0) sortir");

			char choix = _getch();

			if (choix == '0')
			{
				vaisseauChoisi = -1;
				valide = true;
			}
			else
			{
				vaisseauChoisi = choix - '1';
				valide = (vaisseauChoisi >= 0 && vaisseauChoisi < vaisseauxAchetables.size());
			}

			assezRessources = true;
			if (valide && vaisseauChoisi >= 0)
				for (int i = 0; i < vaisseauxAchetables[vaisseauChoisi].getRessourcesNecessaires().size(); i++)
					if (vaisseauxAchetables[vaisseauChoisi].getRessourcesNecessaires()[(Enums::Ressource)i] > ressources[(Enums::Ressource)i])
					{
						assezRessources = false;
						break;
					}
			system("CLS");
		} while (!valide || !assezRessources);

		if (vaisseauChoisi >= 0)
		{
			for (int i = 0; i < vaisseauxAchetables[vaisseauChoisi].getRessourcesNecessaires().size(); i++)
				ressources[(Enums::Ressource)i] -= vaisseauxAchetables[vaisseauChoisi].getRessourcesNecessaires()[(Enums::Ressource)i];
			Utils::print("Vaisseau achete avec succes!");
			vecVaisseau.push_back(vaisseauxAchetables[vaisseauChoisi]);
			vaisseauxAchetables.erase(vaisseauxAchetables.begin() + vaisseauChoisi);
			Utils::attendreEntree();
		}
	}
	else 
	{
		Utils::print("Aucun vaisseau a acheter!");
		Utils::attendreEntree();
	}
}

void Station::passerTour()
{
	tour++;
	string texte = "Un tour a ete passe avec succes! (" + std::to_string(tour - 1) + " -> " + std::to_string(tour) + ")";
	Utils::print(texte);

	for (int i = 0; i < vecVaisseau.size(); i++)
	{
		Vaisseau vaisseau = vecVaisseau[i];
		if (vaisseau.getRetourExplo() == tour)
		{
			vector<Ressource> ressourcesRecoltees = vaisseau.getLoot();

			string texteRessources = "(";
			for (int i = 0; i < ressourcesRecoltees.size(); i++)
			{
				ressources[ressourcesRecoltees[i].getTypeRessource()] += ressourcesRecoltees[i].getQuantite();
				texteRessources += Enums::ressourceToString(ressourcesRecoltees[i].getTypeRessource()) + " (" + std::to_string(ressourcesRecoltees[i].getQuantite()) + ")";
				if (i != ressourcesRecoltees.size() - 1)
					texteRessources += ", ";
			}
			texteRessources += ")";

			string texteVaisseau = "";
			if (Utils::random(1, 11) == 1)
			{
				Vaisseau nouveauVaisseau = FactoryVaisseau::getRandomVaisseau();
				texteVaisseau = "\n" + vaisseau.getNom() + " a trouve un vaisseau! (" + nouveauVaisseau.getNom() + ")";
				vecVaisseau.push_back(nouveauVaisseau);
			}

			string texte = "Le vaisseau " + vaisseau.getNom() + " est revenu de son expedition. " + texteRessources + texteVaisseau;
			vecVaisseau[i].setDepartExplo(0);
			vecVaisseau[i].setRetourExplo(0);
			Utils::print(texte);
		}
	}

	Utils::attendreEntree();
}

int Station::getNbVaisseauxDispos()
{
	int nbDispos = 0;
	for (int i = 0; i < vecVaisseau.size(); i++)
		if (vecVaisseau[i].getDepartExplo() == 0 && vecVaisseau[i].getRetourExplo() == 0)
			nbDispos++;
	return nbDispos;
}

void Station::envoyerVaisseau()
{
	if (getNbVaisseauxDispos() > 0)
	{
		bool valide = true;
		int vaisseauChoisi;
		do
		{
			if (valide)
				Utils::print("Choisissez un vaisseau a envoyer en exploration");
			else
				Utils::print("ENTREZ UN NOMBRE VALIDE");
			for (int i = 0; i < vecVaisseau.size(); i++)
			{
				Vaisseau vaisseau = vecVaisseau[i];
				if (vaisseau.getDepartExplo() == 0 && vaisseau.getRetourExplo() == 0)
				{
					string texte = "(" + std::to_string(i + 1) + ") " + vaisseau.getNom();
					Utils::print(texte);
				}
			}
			Utils::print("(0) sortir");

			char choix = _getch();
			vaisseauChoisi = choix - '1';
			valide = false;

			if (choix == '0')
			{
				vaisseauChoisi = -1;
				valide = true;
			}
			else if (vaisseauChoisi >= 0 && vaisseauChoisi < vecVaisseau.size())
			{
				if (vecVaisseau[vaisseauChoisi].getDepartExplo() == 0 && vecVaisseau[vaisseauChoisi].getRetourExplo() == 0)
					valide = true;
			}

			system("CLS");
		} while (!valide);

		if (vaisseauChoisi >= 0)
		{
			int nbToursPartis = Utils::random(2, 6);
			vecVaisseau[vaisseauChoisi].setDepartExplo(tour);
			vecVaisseau[vaisseauChoisi].setRetourExplo(nbToursPartis + tour);

			string infoDepart = vecVaisseau[vaisseauChoisi].getNom() + " pars pour " + std::to_string(nbToursPartis) + " tours.";
			Utils::print(infoDepart);
			Utils::attendreEntree();
		}
	}
	else
	{
		Utils::print("Aucun vaisseau a envoyer en expedition!");
		Utils::attendreEntree();
	}
}

int Station::getNbRessources()
{
	int nbRessources = 0;
	for (int i = 0; i < ressources.size(); i++)
		nbRessources += ressources[(Enums::Ressource)i];
	return nbRessources;
}

string Station::getInfoRessources()
{
	string texteRessources = "Nombre de ressources: " + std::to_string(getNbRessources()) + "\n";
	for (int i = 1; i < ressources.size(); i++)
		texteRessources += "\t" + std::to_string(ressources[(Enums::Ressource)i]) + " " + Enums::ressourceToString((Enums::Ressource)i) + "\n";
	return texteRessources;
}

string Station::to_string()
{
	return string("INFORMATION DE LA STATION\n") +
		"Tour: " + std::to_string(tour) + "\n" + getInfoRessources() +
		"Nombre de vaisseaux disponibles: " + std::to_string(getNbVaisseauxDispos());
}