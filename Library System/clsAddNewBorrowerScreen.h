#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBorrower.h"
#include"clsStringInputValidation.h"
#include"clsNumberInputValidation.h"
#include"clsCharacterInputValidation.h"
using namespace std;


class clsAddNewBorrowerScreen:protected clsScreen
{
private:


	static void _PrintBorrowerCardInfo(clsBorrower Borrower, string Title = "\nLibrarian Card ")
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
	static clsBorrower _GetEmptyBorrowerToAdd()
	{
		string AccountName = clsStringInputValidation::ReadString("\nEnter An Account Name For The Borrower That You Want To Add In The Form ex: B101 : ", 'B');

		while (clsBorrower::IsBorrowerExist(AccountName))
		{
			cout << "\nA Borrower With [ " << AccountName << " ] Account Name Already Exist Try Again ";
			 AccountName = clsStringInputValidation::ReadString("\nEnter An Account Name For The Borrower That You Want To Add In The Form ex: B101 : ", 'B');
		}

		return clsBorrower::GetBorrowerObjectToAdd(AccountName);

	}
	static void _ReadNewBorrowerInfo(clsBorrower& Borrower)
	{
		Borrower.FirstName(clsStringInputValidation::ReadString("\nEnter Borrower First Name: "));
		Borrower.LastName(clsStringInputValidation::ReadString("\nEnter Borrower Last Name: "));
		Borrower.Age(clsNumberInputValidation<short>::ReadANumberInRange(1, 100, "\nEnter Borrower Age: "));
		Borrower.Birthdate(clsDate(clsStringInputValidation::ReadString("\nEnter The BirthDate {dd/mm/yy}: ")));
		Borrower.Gender(clsCharacterInputValidation::ReadMaleOrFemale("Enter The Borrower Gender {F/M}: "));
		Borrower.Email(clsStringInputValidation::ReadString("\nEnter Borrower Email: ", '@', 10));
		Borrower.PhoneNumber(clsStringInputValidation::ReadString("\nEnter Borrower Phone Number: ", ' ', 10));
		Borrower.Password(clsStringInputValidation::ReadString("\nEntr Borrower Password: ", ' ', 8));
	}


	static void _AddNewBorrower()
	{
		char TryAgain = '!';
		do {
			clsBorrower Borrower = _GetEmptyBorrowerToAdd();
			_ReadNewBorrowerInfo(Borrower);

			char MakeSure = clsCharacterInputValidation::YesOrNo("\nAre You Sure You Want To Add This Borrower To The System: ");

			if (toupper(MakeSure)=='Y')
			{
				clsBorrower::enSaveResult Result = Borrower.Save();

				if (Result == clsBorrower::enSaveResult::svSucceeded)
				{
					cout << "\nYay Borrower is Added successfully To The System ;)\n";
					_PrintBorrowerCardInfo(Borrower);
				}
				else if (Result == clsBorrower::enSaveResult::svFailObjectAlreadyExist)
				{
					cout << "\nAdding Failed Cuz A Borrower With The Same Account Name Already Exist: ";
					TryAgain = clsCharacterInputValidation::YesOrNo("\nDo You Want To Try Again{Y/N}:  ");
				}

			}
			else
			{
				cout << "\n\nHmmmmmmmmm\n\n";
			}
		} while (toupper(TryAgain) == 'Y');
	}


public:

	static void ShowAddNewBorrowerScreen()
	{
		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::pAddNewBarrower))
			return;

		clsScreen::DrawScreenHeader("Add New Borrower");
		_AddNewBorrower();

	}

};

