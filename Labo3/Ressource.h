#pragma once
#include "Enums.h"

class Ressource
{
private:
	int quantite;
	Enums::Ressource typeRessource;

public:
	Ressource(Enums::Ressource ressource, int quantite);
	~Ressource();
	int getQuantite();
	Enums::Ressource getTypeRessource();
	void setQuantite(int quantite);
	void setTypeRessource(Enums::Ressource ressource);
};

