#pragma once
#include<string>
#include<vector>
using namespace std;

class clsString
{
private:

	string _Value = "";

public:

	clsString() ;

	clsString(string Value);


	// Getters   &    Setters
	const string GetValue();
	void SetValue(string Value);
	__declspec(property(get = GetValue, put = SetValue))string Value;


	//   Functions


	//     L  E  N  G  T  H 
	static short KayLength(string S);
	short KayLength();

	static short Length1(string S);
	short Length1();

	static short Length2(string S);
	short Length2();
	


	//In input Validate better
	/*static string ReadString(string Message = "\nEnter A String: ")
	{
		string S = "";
		cout << Message;
		cin.ignore(1, '\n');
		getline(cin, S);
		while (S.empty())
		{
			cout << Message;
			cin.ignore(1, '\n');
			getline(cin, S);
		}
		return S;

	}*/




	static void PrintFirstLetterOfEachWord(string S);
	void PrintFirstLetterOfEachWord();
	// Upper   Lower



	static string ToUpperFirstLetterOfEachWord(string& S);
	string ToUpperFirstLetterOfEachWord();

	static string UpperFirstLetterOfEachWord(string S);
	string UpperFirstLetterOfEachWord();


	static string ToLowerFirstLetterOfEachWord(string& S);
	string ToLowerFirstLetterOfEachWord();


	static string LowerFirstLetterOfEachWord(string S);
	string LowerFirstLetterOfEachWord();
	
	static string ToUpperAllLettersInString(string& S);
	string ToUpperAllLettersInString();

	static string UpperAllLettersInString(string S);
	string UpperAllLettersInString();

	static string ToLowerAllLettersInString(string& S);
	string ToLowerAllLettersInString();

	static string LowerAllLettersInString(string S);
	string LowerAllLettersInString();

	

	static string ToInvertAllCharactersCase(string& S);
	string ToInvertAllCharactersCase();

	static string InvertAllCharactersCase(string S);
	string InvertAllCharactersCase();

	static short CountSmallLetters(string S);
	short CountSmallLetters();

	static short CountCapitalLetters(string S);
	short CountCapitalLetters();

	static short CountAllLettersInString(string S);
	short CountAllLettersInString();

	//In Input Validation
	/*static char ReadCharacter(string Message)
	{
		char C = 'b';
		cout << Message;
		cin >> C;
		return C;
	}*/

	static short CountLetterInString(string S, char C, bool MatchCase=true);


	static void PrintAllVowelsInString(string S);
	void PrintAllVowelsInString();

	static short  CountAllVowelsInString(string S);
	short CountAllVowelsInString();


	static void PrintEachWordInString(string S);
	void PrintEachWordInString();

	static void PrintEachWordInString2(string S, string Del = " ");
	void PrintEachWordInString2(string Del = " ");

	static void PrintEachWordInString3(string S, string Del = " ");

	void PrintEachWordInString3(string Del = " ");

	static short CountEachWordInString(string S, string Del = " ");
	short CountEachWordInString(string Del = " ");

	static vector<string>Split(string S, string Del = " ");
	vector<string>Split(string Del = " ");

	static string TrimLeft(string S);
	string TrimLeft();

	static string TrimRight(string S);
	string TrimRight();

	static string Trim(string S);
	string Trim();

	static string JoinString(vector<string>vWords, string Del = " ");
	static string JoinString(string Arr[100], short ArrayLength, string Del = " ");

	static string ReverseString(string S, string Del = " ");
	string ReverseString(string Del = " ");

	static string ReplaceWord(string S, string WordToReplace, string WordToReplaceTo);
	string ReplaceWord(string WordToReplace, string WordToReplaceTo);

	static string CostumReplaceWord(string S, string WordToReplace, string WordToReplaceTo, bool MatchCase = true);
	string CostumReplaceWord(string WordToReplace, string WordToReplaceTo, bool MatchCase = true);

	static string RemoveAllPunctuation(string S);
	string RemoveAllPunctuation();


	//     I/O FILE

	static vector<string>LoadDataFromFile(string FileName);

	static void AddNewLineToFile(string FileName, string Line);

};
