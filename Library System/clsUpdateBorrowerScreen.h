#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBorrower.h"
#include"clsStringInputValidation.h"
#include"clsCharacterInputValidation.h"
#include"clsNumberInputValidation.h"
using namespace std;

class clsUpdateBorrowerScreen:protected clsScreen 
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
	static clsBorrower _GetBorrowerToUpdate()
	{
		string AccountName = clsStringInputValidation::ReadString("\nEnter The  Account Name For The Borrower That You Want To Update In The Form ex: B101 : ", 'B');

		while (!clsBorrower::IsBorrowerExist(AccountName))
		{
			cout << "\nA Borrower With [ " << AccountName << " ] Account Name Does Not  Exist Try Again ";
			AccountName = clsStringInputValidation::ReadString("\nEnter The Account Name For The Borrower That You Want To Update In The Form ex: B101 : ", 'B');
		}

		return clsBorrower::Find(AccountName);

	}
	static void _ReadUpdatedBorrowerInfo(clsBorrower& Borrower)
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


	static void _UpdateBorrower()
	{
		clsBorrower Borrower = _GetBorrowerToUpdate();
		_PrintBorrowerCardInfo(Borrower);
		char MakeSure = clsCharacterInputValidation::YesOrNo("\nAre You Sure You Want To Update This Borrower Inf {Y/N}: ");
		if (toupper(MakeSure) == 'Y')
		{
			cout << "\nOk I Will Start Reading The New Info: ";
			_ReadUpdatedBorrowerInfo(Borrower);
			MakeSure = clsCharacterInputValidation::YesOrNo("\nDo You Want To Save These Updates In The System {Y/N}: ");
			if (toupper(MakeSure)=='Y')
			{
				clsBorrower::enSaveResult Result = Borrower.Save();

				switch (Result)
				{
				case clsBorrower::enSaveResult::svSucceeded:
				{
					cout << "\nThe Update Are Saved \nThe New Info Is : ";
					_PrintBorrowerCardInfo(Borrower, "\nUpdated Borrower Card");
					break;
				}
				case clsBorrower::enSaveResult::svFailedEmptyObject:
					cout << "\nError!!!! The Update Was Not Save Cuz I Did Not Find Said Borrower In The System :)";
					break;
				}
			}
			else
			{
				cout << "\nOk As if Nothing happed haha";
			}

		}
		else
		{
			cout << "\nHmmmmmmmmmmmmmmmm\n";
		}
	}

public:

	static void ShowUpdateBorrowerScreen()
	{
		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::pUpdateBorrower))
			return;

		clsScreen::DrawScreenHeader("Update Borrower");
		_UpdateBorrower();
	}
};

