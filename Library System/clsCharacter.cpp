#pragma once
#include<iostream>
#include"clsCharacter.h"

using namespace std;

clsCharacter::clsCharacter() {}
clsCharacter::clsCharacter(char C) { clsCharacter::_c = C; }
clsCharacter::clsCharacter(string Name) { clsCharacter::_c = Name[0]; }

char clsCharacter::GetFirstCharacter(string S)
{
	
	return (S.empty() ? '\0' : S[0]);
}

char clsCharacter::GetLastCharacter(string S)
{

	return (S.empty() ? '\0' : S[S.length()-1]);
}

bool clsCharacter::IsAVowel(char C)
{
	C = toupper(C);
	return ((C == 'E') || (C == 'U') || (C == 'O') || (C == 'I') || (C == 'A'));
	
}
bool clsCharacter::IsAVowel()
{
	return clsCharacter::IsAVowel(clsCharacter::_c);
}

char clsCharacter::InvertCharacterCase(char C)
{
	return (isupper(C) ? tolower(C) : toupper(C));
}
char clsCharacter::InvertCharacterCase()
{
	return clsCharacter::InvertCharacterCase(clsCharacter::_c);
}
