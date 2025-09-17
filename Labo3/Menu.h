#pragma once
#include <vector>
#include "Station.h"


using std::tuple;

class Menu
{
private:
	Station station;
	vector<tuple<string, string>> choixs;

public:
	string demanderChoix();
	bool effectuerChoix(string choix);
	Menu(Station station);
	~Menu();
};