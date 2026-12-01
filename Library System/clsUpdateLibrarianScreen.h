#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsNumberInputValidation.h"
#include"clsStringInputValidation.h"
#include"clsCharacterInputValidation.h"

using namespace std;


class clsUpdateLibrarianScreen:protected  clsScreen
{
private:

	static void _PrintLibrarianCardInfo(clsLibrarian Librarian, string Title = "\nLibrarian Card ")
	{
		cout << Title;
		cout << "\n_______________________________________\n";
		cout << "\nUser Name     : " << Librarian.UserName();
		cout << "\nFull Name     : " << Librarian.FullName();
		cout << "\nBirthdate     : " << clsDate::GetStringDate(Librarian.Birthdate());
		cout << "\nAge           : " << Librarian.Age();
		cout << "\nGender        : " << Librarian.GetStringGender();
		cout << "\nPassword      : " << Librarian.Password();
		cout << "\nEmail         : " << Librarian.Email();
		cout << "\nPhone Number  : " << Librarian.PhoneNumber();
		cout << "\nPermissions   : " << Librarian.Permissions();
		cout << "\n_______________________________________\n";

	}

	static clsLibrarian _GetLibrarianToUpdate()
	{
		string UserName = clsStringInputValidation::ReadString("\nEnter The User Name For The Librarian You Want To Update:  ");
		while (!clsLibrarian::IsLibrarianExist(UserName))
		{
			cout << "\nA Librarian With [ " << UserName << "] User Name Does Not  Exist Try Again\n";
			UserName = clsStringInputValidation::ReadString("\nEnter The User Name For The Librarian You Want To Update:  ");
		}
		return clsLibrarian::Find(UserName);
	}

	static clsLibrarian::enPermissions _ReadPermissions()
	{
		int Permissions = 0;

		char Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Librarians Screen{Y/N}: ");
		if (toupper(Answer == 'Y'))
		{
			Permissions += clsLibrarian::enPermissions::pLibrariansScreen;


			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Librarians List Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pLibrarianListScreen;

			}

			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Add New Librarian Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pAddNewLibrarianScreen;

			}

			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Update Librarian Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pUpdateLibrarianScreen;

			}
			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Delete Librarian Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pDeleteLibrarianScreen;

			}

			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Find Librarian Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pFindLibrarian;

			}

			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Librarians History Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pLibrarianHistory;

			}


			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To A Librarian History Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pLibrarianHistory;

			}
		}


		Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Borrowers Screen{Y/N}: ");
		if (toupper(Answer == 'Y'))
		{
			Permissions += clsLibrarian::enPermissions::pBorrowersScreen;


			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Add New Borrower Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pAddNewBarrower;

			}


			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Update Borrower Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pUpdateBorrower;

			}


			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Delete Borrower Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pDeleteBorrower;

			}


			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Find Borrower Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pFindBorrower;

			}


			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Borrowers History Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pBorrowersHistoryScreen;

			}


			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To  A Borrower History Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pBorrowersHistoryScreen;

			}


			Answer = clsCharacterInputValidation::YesOrNo("\nDo You Wnat To Give This Librariean Access To Borrow Screen{Y/N}: ");
			if (toupper(Answer == 'Y'))
			{
				Permissions += clsLibrarian::enPermissions::pBorrowScreen;

			}
		}

		return (clsLibrarian::enPermissions(Permissions));
	}

	static void _ReadUpdatedLibrarianInfo(clsLibrarian& Librarian)
	{
		Librarian.FirstName(clsStringInputValidation::ReadString("\nEnter Librarian First Name: "));
		Librarian.LastName(clsStringInputValidation::ReadString("\nEnter Librarian Lasy Name: "));
		Librarian.Age(clsNumberInputValidation<short>::ReadANumberInRange(1, 100, "\nEnter Librarian Age: "));
		Librarian.Birthdate(clsDate(clsStringInputValidation::ReadString("\nEnter The BirthDate {dd/mm/yy}: ")));
		Librarian.Gender(clsCharacterInputValidation::ReadMaleOrFemale("Enter The Librarian Gender {F/M}: "));
		Librarian.Email(clsStringInputValidation::ReadString("\nEnter Librarian Email: ", '@', 10));
		Librarian.PhoneNumber(clsStringInputValidation::ReadString("\nEnter Librarian Phone Number: ", ' ', 10));
		Librarian.Password(clsStringInputValidation::ReadString("\nEntr Librarian Password: ", ' ', 8));
		Librarian.Permissions(_ReadPermissions());
	}
	static void _UpdateLibrarian()
	{
		clsLibrarian Librarian = _GetLibrarianToUpdate();
		cout << "\nLibratian Is Found:)";
		_PrintLibrarianCardInfo(Librarian);

		char MakeSure = clsCharacterInputValidation::YesOrNo("\nDo You Want To Start Updating This Librarian {Y/N}: ");
		if (toupper(MakeSure) == 'Y')
		{
			cout << "\nOk Lets Start Reading The New Info: ";
			_ReadUpdatedLibrarianInfo(Librarian);
			MakeSure = clsCharacterInputValidation::YesOrNo("\nAre You Sure You Want To Save This Changes{Y/N}: ");
			if (toupper(MakeSure) == 'Y')
			{
				clsLibrarian::enSaveResult Result = Librarian.Save();
				if (Result == clsLibrarian::enSaveResult::svSecceeded)
				{
					cout << "\nUpdate Succeeded";
					_PrintLibrarianCardInfo(Librarian, "\nThe Updated Librarian Info");

				}
				else if (Result == clsLibrarian::enSaveResult::svFaildOjectIsEmpty)
				{
					cout << "\nError Update Faild Cuz Object Is Empty :(";

				}
			}
			else
			{
				cout << "\nOk The Info Are Still The Same :)";
			}
		}
		else
		{
			cout << "\nHmmmm";
		}
	}

public:

	static void ShowUpdateLibrarianScreen()
	{
		system("cls");
		if(clsScreen::DrawPermissionDeniedHeader(clsLibrarian::pUpdateLibrarianScreen))
			return;

		clsScreen::DrawScreenHeader("Update Librarian Screen");
		_UpdateLibrarian();
	}

};

