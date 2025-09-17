#include "Ressource.h"

int Ressource::getQuantite() { return quantite; }

Enums::Ressource Ressource::getTypeRessource() { return typeRessource; }

void Ressource::setQuantite(int quantite) { this->quantite = quantite; }

void Ressource::setTypeRessource(Enums::Ressource ressource) { typeRessource = ressource; }

Ressource::Ressource(Enums::Ressource ressource, int quantite)
{
	typeRessource = ressource;
	this->quantite = quantite;
}

Ressource::~Ressource() { }