#pragma once
#include<iostream>
#include"clsDate.h"
using namespace std;

class clsPerson
{
public:


private:
	enum enGender{Female=70,Male=77,None=0};//In ASCII F=70 And M=77 So I will not need to convert :)

	string _FirstName = "";
	string _LastName = "";
	string _PhoneNumber = "";
	string _Email = "";
	short _Age = 0;
	clsDate _Birthdate;
	enGender _Gender = enGender::None;

public:


	//Add Constructors As U See Fit :)

	clsPerson(string FirstName, string LastName, string Email, string PhoneNumber, short Age, clsDate BirthDate, char Gender)
	{
		_FirstName = FirstName;
		_LastName = LastName;
		_Email = Email;
		_PhoneNumber = PhoneNumber;
		_Age = Age;
		_Gender = (enGender)Gender;
		_Birthdate = BirthDate;
	}

	clsPerson(string FirstName, string LastName, string Email, string PhoneNumber, short Age, string BirthDate, char Gender)
	{
		_FirstName = FirstName;
		_LastName = LastName;
		_Email = Email;
		_PhoneNumber = PhoneNumber;
		_Age = Age;
		_Gender = (enGender)Gender;
		_Birthdate = clsDate(BirthDate);
	}
	
	clsPerson(string FirstName, string LastName, string Email, string PhoneNumber)
	{
		
		_FirstName = FirstName;
		_LastName = LastName;
		_Email = Email;
		_PhoneNumber = PhoneNumber;
	}

	//Getters Setter


	string FirstName()const
	{
		return _FirstName;
	}
	void FirstName(string FirstName)
	{
		_FirstName = FirstName;
	}
	
	string LastName()const
	{
		return _LastName;
	}
	void LastName(string LastName)
	{
		_LastName = LastName;
	}

	string Email()const
	{
		return _Email;
	}
	void Email(string Email)
	{
		_Email = Email;
	}

	string PhoneNumber()const
	{
		return _PhoneNumber;
	}
	void PhoneNumber(string PhoneNumber)
	{
		_PhoneNumber = PhoneNumber;
	}

	short Age()
	{
		return _Age;
	}
	void Age(short Age)
	{
		_Age = Age;
	}

	const enGender Gender()const
	{
		return _Gender;
	}
	void Gender(char Gender)
	{
		_Gender = (enGender)Gender;
	}

	const char* GetStringGender()
	{
		 return (Gender() == enGender::Female)?"Female":"Male";

	}


	clsDate Birthdate()const
	{
		return _Birthdate;
	}
	void Birthdate(clsDate Birthdate)
	{
		_Birthdate = Birthdate;
	}
	void Birthdate(string Birthdate)
	{
		_Birthdate = clsDate(Birthdate);
	}
	void Birthdate(short Day,short Month,short Year)
	{
		_Birthdate =clsDate(Day,Month,Year);
	}


	string FullName(bool Reversed=false)const
	{
		return Reversed?(_LastName+" "+_FirstName) : (_FirstName + " " + _LastName);
	}

};

