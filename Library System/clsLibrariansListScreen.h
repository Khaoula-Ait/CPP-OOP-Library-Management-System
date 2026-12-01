#pragma once
#include<iostream>
#include"clsScreen.h"

using namespace std;

class clsLibrariansListScreen:protected clsScreen
{
private:

	static void _PrintLibrarianLine(clsLibrarian Librarian)
	{
		cout << "\n" << clsUtil::Tabs(1) << "| " << setw(20)<<left << Librarian.FullName();
		cout << "| " << setw(30) << Librarian.Email();;
		cout << "| " << setw(20) << Librarian.PhoneNumber();;
		cout << "| " << setw(10) << Librarian.UserName();
		cout << "| " << setw(20) << Librarian.Permissions();
	}


public:

	static void ShowLibrariansListScreen()
	{
		system("cls");
		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::pLibrarianListScreen))
			return;
		vector<clsLibrarian>vLibrarians = clsLibrarian::GetLibrrariansList();
		size_t NumberOfLibrarians = vLibrarians.size();
		string Subtilte = "( " + to_string(NumberOfLibrarians) + " ) Librarians";
		clsScreen::DrawScreenHeader("Librarians List Screen ", Subtilte);
		cout << "\n" << clsUtil::Tabs(1) << "__________________________________________________________________________________________________________\n";

		cout << "\n" << clsUtil::Tabs(1) << "| " << setw(20) <<left<< "Full Name";
		cout << "| " << setw(30) << "Email";
		cout << "| " << setw(20) << "Phone Number";
		cout << "| " << setw(10) << "UserName";
		cout << "| " << setw(20) << "Permissions";
		cout << "\n" << clsUtil::Tabs(1) << "__________________________________________________________________________________________________________\n";

		if (NumberOfLibrarians == 0)
		{
			cout << "\n" << clsUtil::Tabs(3) << "Sorry There Is No Librarians For Now :(";
		}
		else
		{
			for (clsLibrarian Librarian : vLibrarians)
			{
				_PrintLibrarianLine(Librarian);
			}
		}

		cout << "\n" << clsUtil::Tabs(1) << "__________________________________________________________________________________________________________\n";
	}
};

