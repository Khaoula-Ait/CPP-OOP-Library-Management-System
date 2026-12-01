#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsStringInputValidation.h"
#include"clsCharacterInputValidation.h"
using namespace std;

class clsDeleteLibrarianScreen:protected clsScreen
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

	static clsLibrarian _GetLibrarianToDelete()
	{
		string UserName = clsStringInputValidation::ReadString("\nEnter The User Name For The Librarian You Want To Delete:  ");
		while (!clsLibrarian::IsLibrarianExist(UserName))
		{
			cout << "\nA Librarian With [ " << UserName << "] User Name Does Not  Exist Try Again\n";
			UserName = clsStringInputValidation::ReadString("\nEnter The User Name For The Librarian You Want To Delete:  ");
		}
		return clsLibrarian::Find(UserName);
	}
	static void _DeleteLibrarian()
	{
		clsLibrarian Librarian = _GetLibrarianToDelete();
		cout << "\nLibrraian Found :)";
		_PrintLibrarianCardInfo(Librarian);

		char MakeSure = clsCharacterInputValidation::YesOrNo("\nDo You Want To Delete This Librarian From The System{Y/N}: ");

		if (toupper(MakeSure) == 'Y')
		{
			if (Librarian.Delete())
			{
				cout << "\nThis Libraian Is Deleted From The System :)";
			}
			else
			{
				cout << "\nError The Deletion Faild Cuz Librarian Was Not found in the system :(";
			}
		}
		else
		{
			cout << "\nOk So I Will Keep It Only For Now :)\n";
		}
	}

public:

	static void ShowDeleteLibrarianScreen()
	{

		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::pDeleteLibrarianScreen))
			return;

		clsScreen::DrawScreenHeader("Delete Librarian Screen");
		_DeleteLibrarian();
	}

};

