#include "Menu.h"
#include <string>
#include <tuple>
#include "Utils.h"
#include <iostream>
#include "FactoryVaisseau.h"

using namespace std;
using std::string;
using std::cin;


Menu::Menu(Station station)
{
	this->station = station;

	choixs =
	{
		std::make_tuple("IS", "Voir les informations de la station."),
		std::make_tuple("VS", "Voir la liste des vaisseaux disponibles de la station."),
		std::make_tuple("EV", "Envoyer un vaisseau en exploration."),
		std::make_tuple("AV", "Acheter un nouveau vaisseau."),
		std::make_tuple("PT", "Passer un tour."),
		std::make_tuple("QT", "Quitter le programme.")
	};
}

Menu::~Menu() { } 

string Menu::demanderChoix()
{
	string choixUser;
	bool valide = true;

	system("CLS");
	do
	{
		if (valide)
			Utils::print("Bienvenue au jeu du vaisseau. Effectuez une action:");
		else
			Utils::print("ENTREE INVALIDE");
		for (int i = 0; i < choixs.size(); i++)
		{
			string choix = get<0>(choixs[i]);
			string texte = get<1>(choixs[i]);

			string option = "(" + choix + ")" + " " + texte;

			Utils::print(option);
		}
		Utils::print("Entrez un choix:");
		cin >> choixUser;
		system("CLS");
		for (int i = 0; i < choixs.size(); i++)
		{
			string choix = get<0>(choixs[i]);
			if (choixUser == choix || Utils::upper(choixUser) == choix)
				return choix;
		}
		valide = false;
	} while (!valide);

}

bool Menu::effectuerChoix(string choix)
{
	if (choix == get<0>(choixs[0]))
		station.afficherInfo();
	else if (choix == get<0>(choixs[1]))
		station.afficherVaisseauxDispos();
	else if (choix == get<0>(choixs[2]))
		station.envoyerVaisseau();
	else if (choix == get<0>(choixs[3]))
		station.acheterVaisseau();
	else if (choix == get<0>(choixs[4]))
		station.passerTour();
	else if (choix == get<0>(choixs[choixs.size() - 1]))
		return false;
	return true;
}
