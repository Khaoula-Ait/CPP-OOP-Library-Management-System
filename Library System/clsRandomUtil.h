#pragma once
#include<iostream>
#include<cstdlib>
#include"clsCharacter.h"
using namespace std;

class clsRandomUtil
{

public:
	static void Srand();


	static short GenerateARandomNumberInRange(short From, short To);
		
	static char GenerateARandomCharacter(clsCharacter::enCharacterType Char);

	static string GenerateAWord(clsCharacter::enCharacterType Char, short Length);

};
