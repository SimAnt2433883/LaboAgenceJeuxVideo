#pragma once
#include <string>
using std::string;

class Enums
{
	// je voulais les mettre dans le .cpp mais ca causait beaucoup de problemes
public:
	enum TypeVaisseau
	{
		COMBAT = 1,
		EXPLORATION = 2,
		TRANSPORT = 3
	};

	enum TypeFaction
	{
		GENTILLE = 1,
		MECHANTE = 2
	};

	enum Rang
	{
		JUNIOR = 1,
		SENIOR = 2,
		VETERAN = 3
	};

	enum Ressource
	{
		HYDROGENE = 1,
		METAUX_PRECIEUX = 2,
		MATIERE_NOIRE = 3,
		ARTEFACT = 4,
		DONNEES_SCIENTIFIQUES = 5,

		// laisser en dernier, regarde la taille de l'enum
		RESSOURCE_COUNT
	};

	static string rangToString(Rang rang);
	static string ressourceToString(Ressource ressource);
};
