#pragma once
#include <iostream>
using std::string;

class Utils
{
public:
	static void print(string chaine);
	static int random(int min, int max);
	static void attendreEntree();
	static string upper(string entree);
	static string lower(string entree);
};

