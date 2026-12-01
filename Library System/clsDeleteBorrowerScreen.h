#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBorrower.h"
#include"clsStringInputValidation.h"
#include"clsCharacterInputValidation.h"
using namespace std;

class clsDeleteBorrowerScreen:protected clsScreen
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
	static clsBorrower _GetBorrowerToDelete()
	{
		string AccountName = clsStringInputValidation::ReadString("\nEnter The  Account Name For The Borrower That You Want To Delete From The SystemIn The Form ex: B101 : ", 'B');

		while (!clsBorrower::IsBorrowerExist(AccountName))
		{
			cout << "\nA Borrower With [ " << AccountName << " ] Account Name Does Not  Exist Try Again ";
			 AccountName = clsStringInputValidation::ReadString("\nEnter The  Account Name For The Borrower That You Want To Delete From The SystemIn The Form ex: B101 : ", 'B');
		}

		return clsBorrower::Find(AccountName);

	}

	static void _DeleteBorrower()
	{
		clsBorrower Borrower = _GetBorrowerToDelete();
		cout << "\nBorrower Were Found:\n";
		_PrintBorrowerCardInfo(Borrower, "\nBorrower Card");

		char MakeSure = clsCharacterInputValidation::YesOrNo("\nAre You Sure You Want To Delete this borrower from the system{Y/N}: ");
		if (toupper(MakeSure) == 'Y')
		{
			if (Borrower.Delete())
			{
				cout << "\nOk The Borrower Is Deleted From The System";
			}
			else
			{
				cout << "\nError Deleting Faild !!\n";
			}
		}
		else
		{
			cout << "\nHmmmmmmmmmmmmm\n";
		}
	}

public:


	static void ShowDeleteBorrowerScreen()
	{
		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::enPermissions::pDeleteBorrower))
			return;

		clsScreen::DrawScreenHeader("Delete Borrower Screen");
		_DeleteBorrower();
	}

};

