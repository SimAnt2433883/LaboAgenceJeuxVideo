#include "Enums.h"
#include <string>
using std::string;

string Enums::rangToString(Rang rang)
{
	switch (rang)
	{
		case Enums::Rang::JUNIOR: 
			return "Junior";
		case Enums::Rang::SENIOR: 
			return "Senior";
		case Enums::Rang::VETERAN: 
			return "Veteran";
		default: 
			return "Inconnu";
	}
}

string Enums::ressourceToString(Ressource ressource)
{
	switch (ressource)
	{
		case Enums::Ressource::HYDROGENE:
			return "Hydrogene";
		case Enums::Ressource::METAUX_PRECIEUX:
			return "Metaux precieux";
		case Enums::Ressource::MATIERE_NOIRE:
			return "Matiere noire";
		case Enums::Ressource::ARTEFACT:
			return "Artefact";
		case Enums::Ressource::DONNEES_SCIENTIFIQUES:
			return "Donnees scientifiques";
		default:
			return "Inconnu";
	}
}
