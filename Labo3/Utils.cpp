#include "Utils.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include "conio.h"
#include <algorithm>
#include <cctype>

using std::string;
using std::cout;

void Utils::print(string chaine)
{
	cout << chaine + "\n";
}

int Utils::random(int min, int max)
{
	return (min + rand() % (max - min));
}

void Utils::attendreEntree()
{
	print("Appuyez sur une touche pour continuer");
	_getch();
	system("CLS");
}

string Utils::lower(string entree) {
    string resultat = entree;
    transform(resultat.begin(), resultat.end(), resultat.begin(), [](unsigned char c) { return std::tolower(c); });
    return resultat;
}

string Utils::upper(string entree) {
    string resultat = entree;
    std::transform(resultat.begin(), resultat.end(), resultat.begin(), [](unsigned char c) { return std::toupper(c); });
    return resultat;
}
