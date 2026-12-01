#pragma once
#include<iostream>
#include<fstream>
#include"clsCharacter.h"
#include "clsString.h"
using namespace std;



clsString::clsString() {}

clsString::clsString(string Value)
{
	clsString::_Value = Value;
}


// Getters   &    Setters
const string clsString::GetValue()
{
	return clsString::_Value;
}
void clsString::SetValue(string Value)
{
	clsString::_Value = Value;
}
//__declspec(property(get = GetValue, put = SetValue))string Value;


//   Functions


//     L  E  N  G  T  H 
short clsString::KayLength(string S)
	{
		char* P = &S[0];
		short L = 0;
		while (*P != '\0')
		{
			P = &S[++L];

		}
		return L;

	}
short clsString::KayLength()
	{
		return KayLength(clsString::_Value);
	}

 short clsString::Length1(string S)
	{
		short L = 0;
		while (S[L] != '\0')
		{
			L++;
		}
		return L;
	}
short clsString::Length1()
	{
		return clsString::Length1(clsString::_Value);
	}

 short clsString::Length2(string S)
	{
		const char* P = S.c_str();
		short L = 0;

		while (*P != '\0')
		{
			L++;
			P++;
		}
		return L;
	}
short clsString::Length2()
	{
		return clsString::Length2(clsString::_Value);
	}






 void clsString::PrintFirstLetterOfEachWord(string S)
{
	bool IsFirstLetter = true;
	cout << "\nThe First Letter Of Each String Is : ";
	for (short i = 0; i < S.length(); i++)
	{
		if (IsFirstLetter && S[i] != ' ')
		{
			cout << "  " << S[i];
		}

		IsFirstLetter = (S[i] == ' ');
	}
}
void clsString::PrintFirstLetterOfEachWord()
	{
		clsString::PrintFirstLetterOfEachWord(clsString::_Value);
	}

// Upper   Lower



 string clsString::ToUpperFirstLetterOfEachWord(string& S)
	{
		bool IsFirstLetter = true;

		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (IsFirstLetter && S[i] != ' ')
			{
				S[i] = toupper(S[i]);
			}
			IsFirstLetter = (S[i] == ' ');
		}
		return S;
	}
string clsString::ToUpperFirstLetterOfEachWord()
	{
		return  clsString::ToUpperFirstLetterOfEachWord(clsString::_Value);
	}

 string clsString::UpperFirstLetterOfEachWord(string S)
	{
		bool IsFirstLetter = true;

		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (IsFirstLetter && S[i] != ' ')
			{
				S[i] = toupper(S[i]);
			}
			IsFirstLetter = (S[i] == ' ');
		}
		return S;
	}
string clsString::UpperFirstLetterOfEachWord()
	{
		return  clsString::UpperFirstLetterOfEachWord(clsString::_Value);
	}


string clsString::ToLowerFirstLetterOfEachWord(string& S)
	{
		bool IsFirstLetter = true;

		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (IsFirstLetter && S[i] != ' ')
			{
				S[i] = tolower(S[i]);
			}
			IsFirstLetter = (S[i] == ' ');
		}
		return S;
	}
string clsString::ToLowerFirstLetterOfEachWord()
	{
		return  clsString::ToLowerFirstLetterOfEachWord(clsString::_Value);
	}



string clsString::LowerFirstLetterOfEachWord(string S)
	{
		bool IsFirstLetter = true;

		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (IsFirstLetter && S[i] != ' ')
			{
				S[i] = tolower(S[i]);
			}
			IsFirstLetter = (S[i] == ' ');
		}
		return S;
	}
string clsString::LowerFirstLetterOfEachWord()
	{
		return  clsString::LowerFirstLetterOfEachWord(clsString::_Value);
	}

string clsString::ToUpperAllLettersInString(string& S)
	{
		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (S[i] != ' ')
				S[i] = toupper(S[i]);
		}
		return S;
	}
string clsString::ToUpperAllLettersInString()
{
	return clsString::ToUpperAllLettersInString(clsString::_Value);
}

 string clsString::UpperAllLettersInString(string S)
	{
		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (S[i] != ' ')
				S[i] = toupper(S[i]);
		}
		return S;
	}
string clsString::UpperAllLettersInString()
	{
		return clsString::UpperAllLettersInString(clsString::_Value);
	}

string clsString::ToLowerAllLettersInString(string& S)
	{
		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (S[i] != ' ')
				S[i] = tolower(S[i]);
		}
		return S;
	}
string clsString::ToLowerAllLettersInString()
	{
		return clsString::ToLowerAllLettersInString(clsString::_Value);
	}

string clsString::LowerAllLettersInString(string S)
	{
		for (short i = 0; i < clsString::KayLength(S); i++)
		{
			if (S[i] != ' ')
				S[i] = tolower(S[i]);
		}
		return S;
	}
string clsString::LowerAllLettersInString()
	{
		return clsString::LowerAllLettersInString(clsString::_Value);
	}



string clsString::ToInvertAllCharactersCase(string& S)
	{
		for (short i = 0; i < clsString::Length2(S); i++)
		{
			if (S[i] != ' ')
				S[i] = clsCharacter::InvertCharacterCase(S[i]);
		}
		return S;
	}
string clsString::ToInvertAllCharactersCase()
	{
		return clsString::ToInvertAllCharactersCase(clsString::_Value);
	}

string clsString::InvertAllCharactersCase(string S)
	{
		for (short i = 0; i < clsString::Length2(S); i++)
		{
			if (S[i] != ' ')
				S[i] = clsCharacter::InvertCharacterCase(S[i]);
		}
		return S;
	}
string clsString::InvertAllCharactersCase()
	{
		return clsString::InvertAllCharactersCase(clsString::_Value);
	}

 short clsString::CountSmallLetters(string S)
	{
		short SmallLettersCounter = 0;
		for (short i = 0; i < clsString::Length2(S); i++)
		{
			if (islower(S[i]))
				SmallLettersCounter++;
		}
		return SmallLettersCounter;
	}
short clsString::CountSmallLetters()
	{
		return  clsString::CountSmallLetters(clsString::_Value);
	}


 short clsString::CountCapitalLetters(string S)
	{
		short CapitalLettersCounter = 0;
		for (short i = 0; i < clsString::Length2(S); i++)
		{
			if (isupper(S[i]))
				CapitalLettersCounter++;
		}
		return CapitalLettersCounter;
	}
short clsString::CountCapitalLetters()
	{
		return  clsString::CountCapitalLetters(clsString::_Value);
	}

 short clsString::CountAllLettersInString(string S)
	{
		short LettersCounter = 0;
		for (short i = 0; i < clsString::Length2(S); i++)
		{
			if (S[i] != ' ')
				LettersCounter++;
		}
		return LettersCounter;
	}
short clsString::CountAllLettersInString()
	{
		return clsString::CountAllLettersInString(clsString::_Value);
	}

//In Input Validation
/*static char ReadCharacter(string Message)
{
	char C = 'b';
	cout << Message;
	cin >> C;
	return C;
}*/

short clsString::CountLetterInString(string S, char C, bool MatchCase)
{
	short CharacterFrequencyCounter = 0;
	for (short i = 0; i < clsString::Length2(S); i++)
	{
		if (MatchCase)
		{
			if (S[i] == C)
				CharacterFrequencyCounter++;
		}
		else
		{
			if (toupper(S[i]) == toupper(C))
				CharacterFrequencyCounter++;
		}

	}
	return CharacterFrequencyCounter;
}



 void clsString::PrintAllVowelsInString(string S)
{
	cout << "\n All Vowels In The String is: ";
	for (short i = 0; i < clsString::Length2(S); i++)
	{
		if (clsCharacter::IsAVowel(S[i]))
			cout << "  " << S[i];
	}
}
void clsString::PrintAllVowelsInString()
{
	clsString::PrintAllVowelsInString(clsString::_Value);
}

short  clsString::CountAllVowelsInString(string S)
	{
		short VowelsCounter = 0;
		cout << "\n All Vowels In The String is: ";
		for (short i = 0; i < Length2(S); i++)
		{
			if (clsCharacter::IsAVowel(S[i]))
				VowelsCounter++;
		}
		return VowelsCounter;
	}
short clsString::CountAllVowelsInString()
{
	return clsString::CountAllVowelsInString(clsString::_Value);
}


void clsString::PrintEachWordInString(string S)
{
	string Word = "";
	bool IsFirstLetter = true;
	bool IsLastLetter = false;
	cout << "\nPrinting Each Word In The String: ";

	for (short i = 0; i < clsString::Length2(S); i++)
	{
		while (IsFirstLetter && S[i] != ' ')
		{
			Word += S[i];
			i++;
			if (IsLastLetter = (S[i + 1] == ' ') || i == S.length())
				break;

		}
		if (Word != "")
			cout << "\n" << Word;
		Word = "";
		IsFirstLetter = (S[i] == ' ');
	}
}
void clsString::PrintEachWordInString()
	{
		clsString::PrintEachWordInString(clsString::_Value);
	}

void clsString::PrintEachWordInString2(string S, string Del)
	{
		cout << "\nPrinting Each Word In The String: ";

		string Word = "";
		int Pos = 0;

		while ((Pos = S.find(Del)) != std::string::npos)
		{
			Word = S.substr(0, Pos);
			if (Word != "")
				cout << "\n" << Word;

			S.erase(0, Pos + Del.length());
		}
		if (S != "")
			cout << "\n" << S;

	}
void clsString::PrintEachWordInString2(string Del )
{
	clsString::PrintEachWordInString2(clsString::_Value, Del);
}

 void clsString::PrintEachWordInString3(string S, string Del )
{
	int Start = 0, End = 0;
	string Word = "";
	cout << "\nThe Words In Your String Are: \n";

	while ((End = S.find(Del, Start)) != std::string::npos)
	{
		Word = S.substr(Start, End - Start);
		if (Word != " ")
			cout << "\n" << Word;

		Start = End + Del.length();
	}

	if (Start < S.length())
	{
		Word = S.substr(Start, S.length() - Start);
		cout << Word;
	}

}

void clsString::PrintEachWordInString3(string Del)
	{
		clsString::PrintEachWordInString3(clsString::_Value, Del);
	}

short clsString::CountEachWordInString(string S, string Del)
	{
		short WordCounter = 0;
		string Word = "";
		short Pos = 0;
		while ((Pos = S.find(Del)) != std::string::npos)
		{
			Word = S.substr(0, Pos);
			if (Word != "")
				WordCounter++;

			S.erase(0, Pos + Del.length());
		}
		if (S != "")
			WordCounter++;
		return WordCounter;


	}
short clsString::CountEachWordInString(string Del )
{
	return clsString::CountEachWordInString(clsString::_Value, Del);
}

vector<string>clsString::Split(string S, string Del)
{
	string Word = "";
	short Pos = 0;
	vector<string>vWords;
	while ((Pos = S.find(Del)) != std::string::npos)
	{
		Word = S.substr(0, Pos);
		if (Word != "")
			vWords.push_back(Word);
		S.erase(0, Pos + Del.length());
	}
	if (S != "")
		vWords.push_back(S);
	return vWords;
}
vector<string>clsString::Split(string Del)
{
	return clsString::Split(clsString::_Value, Del);
}

 string clsString::TrimLeft(string S)
{
	for (short i = S.length() - 1; i >= 0; i--)
	{
		if (S[i] != ' ')
			return (S.substr(0, i));
	}
}
string clsString::TrimLeft()
{
	return clsString::TrimLeft(clsString::_Value);
}

 string clsString::TrimRight(string S)
{
	for (short i = 0; i < S.length(); i++)
	{
		if (S[i] != ' ')
			return (S.substr(i, S.length()));
	}
}
string clsString::TrimRight()
{
	return clsString::TrimRight(clsString::_Value);
}

 string clsString::Trim(string S)
{
	return (clsString::TrimLeft(clsString::TrimRight(S)));
}
string clsString::Trim()
{
	return clsString::Trim(clsString::_Value);
}

 string clsString::JoinString(vector<string>vWords, string Del )
	{
		string S = "";
		vector<string>::iterator Iter = vWords.begin();
		bool IsFirstWord = true;
		for (Iter; Iter != vWords.end(); Iter++)
		{
			if (!IsFirstWord)
				S += Del;
			S += *Iter;
			IsFirstWord = false;
		}
		return S;// (S.substr(0, S.length() - Del.length()));
	}

 string clsString::JoinString(string Arr[100], short ArrayLength, string Del)
	{
		string S = "";
		bool IsFirstLetter = true;
		for (short i = 0; i < ArrayLength; i++)
		{
			if (!IsFirstLetter)
				S += Del;
			S += Arr[i];

			IsFirstLetter = false;
		}
		return S;  //.substr(0, S.length() - Del.length());
	}

 string clsString::ReverseString(string S, string Del)
	{
		string Reversed = "";
		vector<string>vS = clsString::Split(S, Del);

		vector<string>::iterator Iter = vS.end();

		bool IsFirstWord = true;

		for (Iter; Iter > vS.begin(); Iter--)
		{
			if (!IsFirstWord)
				Reversed += Del;
			Reversed += *(Iter - 1);
			IsFirstWord = false;
		}

		return Reversed;
	}
string clsString::ReverseString(string Del)
	{
		return clsString::ReverseString(clsString::_Value, Del);
	}

 string clsString::ReplaceWord(string S, string WordToReplace, string WordToReplaceTo)
	{
		return S.replace(S.find(WordToReplace), WordToReplace.length(), WordToReplaceTo);
	}
string clsString::ReplaceWord(string WordToReplace, string WordToReplaceTo)
{
	return clsString::ReplaceWord(clsString::_Value, WordToReplace, WordToReplaceTo);
}

 string clsString::CostumReplaceWord(string S, string WordToReplace, string WordToReplaceTo, bool MatchCase)
	{
		vector<string>vS = clsString::Split(S, " ");
		for (string& Word : vS)
		{
			if (MatchCase)
			{
				if (Word == WordToReplace)
					Word = WordToReplaceTo;
			}
			else
			{
				if (clsString::UpperAllLettersInString(Word) == clsString::UpperAllLettersInString(WordToReplace))
					Word = WordToReplaceTo;
			}
		}
		return JoinString(vS, " ");
	}
string clsString::CostumReplaceWord(string WordToReplace, string WordToReplaceTo, bool MatchCase )
{
	return clsString::CostumReplaceWord(clsString::_Value, WordToReplace, WordToReplaceTo, MatchCase = true);
}

 string clsString::RemoveAllPunctuation(string S)
{
	for (short i = 0; i < S.length(); i++)
	{
		if (!ispunct(S[i]))
			S += S[i];
	}
	return S;
}
string clsString::RemoveAllPunctuation()
{
	return clsString::RemoveAllPunctuation(clsString::_Value);
}

vector<string> clsString::LoadDataFromFile(string FileName)
{
	fstream MyFile;
	vector<string>vFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			vFile.push_back(Line);
		}
		MyFile.close();
	}
	return vFile;
}

void clsString::AddNewLineToFile(string FileName, string Line)
{
	fstream MyFile;
	MyFile.open(FileName, ios::app | ios::out);
	if (MyFile.is_open())
	{

		MyFile << Line << "\n";
		MyFile.close();
	}
}
