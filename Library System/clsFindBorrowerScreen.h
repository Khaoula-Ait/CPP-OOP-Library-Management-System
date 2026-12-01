#pragma once
#include<iostream>
#include"clsBorrower.h"
#include"clsScreen.h"
#include"clsStringInputValidation.h"

using namespace std;


class clsFindBorrowerScreen:protected clsScreen
{
private:
	static void _PrintBorrowerCardInfo(clsBorrower Borrower, string Title = "\nBorrower Card ")
	{
		cout << Title;
		cout << "\n_______________________________________\n";
		cout << "\nUser Name     : " << Borrower.AccountName();
		cout << "\nFull Name     : " << Borrower.FullName();
		cout << "\nBirthdate     : " << clsDate::GetStringDate(Borrower.Birthdate());
		cout << "\nAge           : " << Borrower.Age();
		cout << "\nGender        : " << Borrower.GetStringGender();
		cout << "\nPassword      : " << Borrower.Password();
		cout << "\nEmail         : " << Borrower.Email();
		cout << "\nPhone Number  : " << Borrower.PhoneNumber();
		cout << "\n_______________________________________\n";

	}
	static clsBorrower _GetBorrower()
	{
		string AccountName = clsStringInputValidation::ReadString("\nEnter The  Account Name For The Borrower That You Are Looking For In The Form ex: B101 : ", 'B');

		while (!clsBorrower::IsBorrowerExist(AccountName))
		{
			cout << "\nA Borrower With [ " << AccountName << " ] Account Name Does Not  Exist Try Again ";
			 AccountName = clsStringInputValidation::ReadString("\nEnter The  Account Name For The Borrower That You Are Looking For In The Form ex: B101 : ", 'B');
		}

		return clsBorrower::Find(AccountName);

	}

	static void _FindBorrower()
	{
		clsBorrower Borrower = _GetBorrower();
		cout << "\nBorrower Is Found\n";
		_PrintBorrowerCardInfo(Borrower);
	}

public:

	static void ShowFindBorrowerScreen()
	{
		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::pFindBorrower))
			return;

		clsScreen::DrawScreenHeader("Find Borrower Screen");
		_FindBorrower();
	}

};

