#include<iostream>
#include<string>
#include"clsStringInputValidation.h"

using namespace std;

string clsStringInputValidation::ReadString(string Message, char Contains, int MinLength, int MaxLength)
{
	/*string Input = "";
	cout << Message;
	if (cin.peek() == '\n')cin.ignore();
	getline(cin, Input);
	while (Input.length() < MinLength || (Contains != ' ' && Input.find(Contains) == std::string::npos))
	{
		while (Input.length() < MinLength)
		{
			cout << "\nMake Sure Your Input is Atleast " << MinLength << " Characters: ";
			cout << Message;
			if (cin.peek() == '\n')cin.ignore();
			getline(cin, Input);
		}

		while (Contains != ' ' && Input.find(Contains) == std::string::npos)
		{
			cout << "\nMake Sure It Conatains ' " << Contains << " ' ";
			if (cin.peek() == '\n')cin.ignore();
			getline(cin, Input);
		}
	}
	return Input;*/

	//Why Beautiful Code

	while (true)
	{
		

		string Input = "";
		cout  << Message;
		//cout.flush();

		if (cin.peek() == '\n')
			cin.ignore(1, '\n');

		getline(cin, Input);

		bool OkMaxLength = Input.length() <= MaxLength;
		bool OkMinLength = Input.length() >= MinLength;
		bool OkLength = OkMaxLength && OkMinLength;

		bool ContainsCharacter = (Contains != ' ') ? (Input.find(Contains)!=string::npos) : true;
	
		if (OkLength && ContainsCharacter)
			return Input;

		if (!OkMaxLength)
			cout << "\nMake Sure The Input Contains Less Then Or equal to  " << MaxLength << " Characters.";

		if (!OkMinLength)
			cout << "\nMake Sure The Input Contains Greater Then Or equal to  " << MinLength << " Characters.";

		if (!ContainsCharacter)
			cout << "\nMake sure the input conatains the character: " << Contains;

	}
}

string clsStringInputValidation::ReadEmail(string Message )
{
	string Email = ReadString(Message, '@', 10, 30);
	size_t  Pos = Email.find('@');

	while (true)
	{
		bool RightEnd = Email.substr(Pos + 1, Email.length() - Pos) == "gmail.com";

		if (Email[0] != '@' && RightEnd)
			return Email;

		if (Email[0] == '@')
			cout << "\n\'@\' Cant Be in The begginning";
		if (!RightEnd)
			cout << "\nYour Email Need To End With gmail.com\ntry again\n";

		Email = ReadString(Message, '@', 10, 30);
	}
	return Email;
}

string clsStringInputValidation::ReadStringInFormat(string Message , string Formate)
{
	string Input = ReadString(Message);

	bool StartMatch = false;
	bool RightLength = false;
	while(true)
	{
		StartMatch = (Input[0] == Formate[0]);
		RightLength = (Input.length() == Formate.length());

		if (StartMatch && RightLength)
			return Input;

		if (!StartMatch)
		{
			cout << "\nThe Input Need To Start With " << Formate[0];
		}

		if (!RightLength)
		{
			cout << "\nThe Input Need To Containe " << Formate.length() << " Characters";
		}

		Input = ReadString(Message);

	}
}