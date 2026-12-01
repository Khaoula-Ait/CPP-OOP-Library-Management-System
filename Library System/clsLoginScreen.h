#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsStringInputValidation.h"
#include"Globale.h"
#include"clsMainLibrarySystemScreen.h"
using namespace std;

class clsLoginScreen
{
private:

	static bool _Login()
	{
		string UserName = "", Password = "";
		bool LoginFail = false;
		short TrailsCounter = 3;
		do
		{
			if (LoginFail)
			{
				system("cls");
				clsScreen::DrawScreenHeader("Login Screen");
				if (TrailsCounter == 1)
				{
					system("cls");
					clsScreen::DrawScreenHeader("Loged out");
					return false;

				}

				cout << "\nInvalid UserName/Password";
				cout << "\nYou Still Have " << --TrailsCounter << " Trails.";
			}
			UserName = clsStringInputValidation::ReadString("\nEnter UserName: ");
			Password = clsStringInputValidation::ReadString("\nEnter Password: ");

			CurrentLibrarian = clsLibrarian::Find(UserName, Password);
			LoginFail = CurrentLibrarian.IsEmpty();

		} while (LoginFail && TrailsCounter>0);
		if (!LoginFail)
		{
			clsMainLibrarySystemScreen::ShowMainLibrarySystemScreen();
			return true;
		}
	}

public:

	static bool ShowLoginScreen()
	{
		system("cls");
		clsScreen::DrawScreenHeader("Login Screen");
		return _Login();
	}


};

