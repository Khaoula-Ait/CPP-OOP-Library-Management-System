#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsNumberInputValidation.h"
#include"clsMainLibrariansScreen.h"
#include"clsMainBorrowersScreen.h"
#include"clsBooksMainScreen.h"
using namespace std;

class clsMainLibrarySystemScreen
{
private:

	enum enMainMenuOptions{eLibrarians=1,eBorrowes=2,eBooks=3,eLibraryAreas=4,eLogout=5};

	static void _GoBackToMainMenuScreen()
	{
		cout << "\nPress Any Key To Go Back To Main Menu Screen............\n";
		system("Pause>0");
		ShowMainLibrarySystemScreen();
	}

	static enMainMenuOptions _ReadOption()
	{
		short Num = 0;
		Num = clsNumberInputValidation<short>::ReadANumberInRange(1, 5,"\n"+clsUtil::Tabs(6) + "Choose What You Want To Do [1 To 5]: ");
		return (enMainMenuOptions)Num;
	}

	static void _PrintMainMenu()
	{	cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(8) << "\033[1m" << "Main Menu" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(6) << " [1] Librarians.";
		cout << "\n" << clsUtil::Tabs(6) << " [2] Borrowes.";
		cout << "\n" << clsUtil::Tabs(6) << " [3] Books.";
		cout << "\n" << clsUtil::Tabs(6) << " [4] Library Area.";
		cout << "\n" << clsUtil::Tabs(6) << " [5] Logout.";
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";

	}

	static void _ShowLibrariansScreen()
	{
		//cout << "\nLibrarians Screen Will Be Here :)\n";
		clsMainLibrariansScreen::ShowMainLibrariansScreen();
	}

	static void _ShowBorrowersScreen()
	{
		//cout << "\nBorrowers Screen Will Be Here :)\n";
		clsMainBorrowersScreen::ShowMainBorrwersScreen();
	}

	static void _ShowBooksScreen()
	{
		//cout << "\nBooks Screen Will Be Here :)\n";
		clsBooksMainScreen::ShowBooksMainScreen();
	}

	static void _ShowLibraryAreasScreen()
	{
		cout << "\nLibrary Areas Screen Will Be Here :)\n";
	}

	static void _PerformMainMenuOption(enMainMenuOptions Option)
	{
		switch (Option)
		{
		case enMainMenuOptions::eLibrarians:
		{
			system("cls");
			_ShowLibrariansScreen();
			_GoBackToMainMenuScreen();
			break;
		}
		case enMainMenuOptions::eBorrowes:
		{
			system("cls");
			_ShowBorrowersScreen();
			_GoBackToMainMenuScreen();
			break;
		}
		case enMainMenuOptions::eBooks:
		{
			system("cls");
			_ShowBooksScreen();
			_GoBackToMainMenuScreen();
			break;
		}
		case enMainMenuOptions::eLibraryAreas:
		{
			system("cls");
			_ShowLibraryAreasScreen();
			_GoBackToMainMenuScreen();
			break;
		}
		case enMainMenuOptions::eLogout:
			break;

		}
	}

public:

	static void ShowMainLibrarySystemScreen()
	{
		system("cls");
		clsScreen::DrawScreenHeader("Library System");
		_PrintMainMenu();
		_PerformMainMenuOption(_ReadOption());
	
	}

};

