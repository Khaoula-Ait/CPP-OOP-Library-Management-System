#pragma once
#include<iostream>

using namespace std;

template<class T>
class clsNumberInputValidation
{
public:

	static T ReadANumber(string Message = "\nEnter  A Number:  ")
	{
		T Num = 0;
		cout << Message;
		while (!(cin >> Num))
		{
			cin.clear();
			cin.ignore(numeric_limits<std::streamsize>::max(), '\n'); 
			cout << "\nPlease make sure the input consists of digits only. :) ";
			cout << Message;
			
		}
		return Num;
	}

	static T ReadAPostiveNumber(string Message = "\nEnter A Positive Number: ")
	{
		T Num = 0;
		Num = ReadANumber(Message);
		while (Num < 0)
		{
			cout << "\nThe Number Need To Be Positive: ";
			Num = ReadANumber(Message);
		}
		return Num;
	}

	static T ReadANumberInRange(T From, T To, string Message = "\nEnter A Number In Range: ")
	{
		T Num = 0;
		Num = ReadANumber(Message);
		while (Num<From||Num>To)
		{
			cout << "\nThe Number Need To be between { "<<From<<" And "<<To<<" }: ";
			Num = ReadANumber(Message);
		}
		return Num;
	}

	static T ReadANegativeNumber(string Message = "\nEnter A Negative Number: ")
	{
		T Num = 0;
		Num = ReadANumber(Message);
		while (Num >= 0)
		{
			cout << "\nThe Number Need To Be Negative: ";
			Num = ReadANumber(Message);
		}
		return Num;
	}

	static T ReadANumberOutsideOfRange(T From, T To, string Message = "\nEnter A Number Outsite Range")
	{
		T Num = 0;
		Num = ReadANumber(Message);

		while (Num>=From&&Num<=To)
		{
			cout << "\nThe Number Need To Be Less Then " << From << " Or Grater Then " << To<<" .\n";
			Num = ReadANumber(Message);

		}
		return Num;
	}

};
