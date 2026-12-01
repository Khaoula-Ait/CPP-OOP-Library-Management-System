#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsStringInputValidation.h"
using namespace std;

class clsFindLibrarianScreen:protected clsScreen
{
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
	static clsLibrarian _GetLibrarian()
	{
		string UserName = clsStringInputValidation::ReadString("\nEnter The User Name For The Librarian You Are Looking For:  ");
		while (!clsLibrarian::IsLibrarianExist(UserName))
		{
			cout << "\nA Librarian With [ " << UserName << "] User Name Does Not Exist Try Again\n";
			UserName = clsStringInputValidation::ReadString("\nEnter The User Name For The Librarian You Are Looking For:  ");
		}
		return clsLibrarian::GetLibrarianToAdd(UserName);
	}

	static void _FindLibrarian()
	{
		clsLibrarian Librarian = _GetLibrarian();
		cout << "\nYay The Librarian That You Are Looking For Is Found ";
		_PrintLibrarianCardInfo(Librarian);
	}

public:

	static void ShowFindLibrarianScreen()
	{
		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::enPermissions::pFindLibrarian))
			return;

		clsScreen::DrawScreenHeader("Find Librarian Screen");
		_FindLibrarian();
	}

};

