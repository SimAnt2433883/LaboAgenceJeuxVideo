#include <iostream>
#include "Faction.h"
#include "VaisseauTransport.h"
#include "VaisseauExploration.h"
#include "VaisseauCombat.h"
#include "Utils.h"
#include "FactoryVaisseau.h"
#include "Station.h"
#include "Menu.h"

int main()
{
	srand(time(0));

	bool rester = true;
	Menu menu((Station()));

	do 
	{
		string choix = menu.demanderChoix();
		rester = menu.effectuerChoix(choix);
	} while (rester);

	Utils::print("Merci d'avoir utiliser ce programme.");
}

