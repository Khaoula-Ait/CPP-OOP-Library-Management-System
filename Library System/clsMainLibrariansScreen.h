#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsNumberInputValidation.h"
#include"clsLibrariansListScreen.h"
#include"clsAddNewLibrarianScreen.h"
#include"clsUpdateLibrarianScreen.h"
#include"clsDeleteLibrarianScreen.h"
#include"clsFindLibrarianScreen.h"

using namespace std;


class clsMainLibrariansScreen:protected clsScreen 
{
private:

	enum enLibrariansMenuOptions{eShowList=1,eAddNewLibrarian=2,eUpdateLibrarian=3,eDeleteLibrarian=4,eFindLibrarian=5,
	eShowAllLibrariansHistory=6,eShowALibrarianHistory=7,eGoBackToMainMenu=8};

	static void _GoBackToMainMenu()
	{
		cout << "\nPress Any Key To Go Back To Main Menu.....";
		system("pause>0");
		ShowMainLibrariansScreen();
	}

	static enLibrariansMenuOptions _ReadOptions()
	{
		short Num = 0;
		Num = clsNumberInputValidation<short>::ReadANumberInRange(1, 8, "\n" + clsUtil::Tabs(6) + "Choose What You Want To Do [1 To 8]: ");
		return (enLibrariansMenuOptions)Num;
	}
	    
	static void _PrintLibrariansMainMenu()
	{
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(8) << "\033[1m" << "Librarians Menu" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(6) << " [1] Show Librarians List.";
		cout << "\n" << clsUtil::Tabs(6) << " [2] Add New Librarian.";
		cout << "\n" << clsUtil::Tabs(6) << " [3] Update Librarian Info.";
		cout << "\n" << clsUtil::Tabs(6) << " [4] Delete Librarian.";
		cout << "\n" << clsUtil::Tabs(6) << " [5] Find Librarian.";
		cout << "\n" << clsUtil::Tabs(6) << " [6] Show All Librarians Hostory.";
		cout << "\n" << clsUtil::Tabs(6) << " [7] Show A Librarians Hostory.";
		cout << "\n" << clsUtil::Tabs(6) << " [8] Go Back To Main Menu Screen.";
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";

	}


	static void _ShowLibrariansListScreen()
	{
		//cout << "\nLibrarian List Screen Will Be Here:)";
		clsLibrariansListScreen::ShowLibrariansListScreen();

	}

	static void _ShowAddNewLibrarianScreen()
	{
		//cout << "\nAdd New Librarian Screen Will Be Here :)";
		clsAddNewLibrarianScreen::ShowAddNewLibrarianScreen();
	}

	static void _ShowUpdateLibrarianScreen()
	{
		//cout << "\nUpdate Librarian Sreen Will Be Here :)";
		clsUpdateLibrarianScreen::ShowUpdateLibrarianScreen();

	}

	static void _ShowDeleteLibrarianScreen()
	{
		//cout << "\nDelete Librarian Screen Will Be Here:)";
		clsDeleteLibrarianScreen::ShowDeleteLibrarianScreen();
	}

	static void _ShowFindLibrarianScreen()
	{
		//cout << "\nFind Librarian Screen Will Be Here:)";
		clsFindLibrarianScreen::ShowFindLibrarianScreen();
	}

	static void _ShowAllLibrariansHistoryScreen()
	{
		cout << "\nAll Librarians History Screen Will Be Here:)";
	}

	static void _ShowALibrarianHistoryScreen()
	{
		cout << "\nShow A Librarian History Screen Will Be Here :)";
	}


	static void _PerformeLibrariansOpions(enLibrariansMenuOptions Option)
	{
		switch (Option)
		{
		case enLibrariansMenuOptions::eShowList:
		{
			system("cls");
			_ShowLibrariansListScreen();
			_GoBackToMainMenu();
			break;
		}
		case enLibrariansMenuOptions::eAddNewLibrarian:
		{
			system("cls");
			_ShowAddNewLibrarianScreen();
			_GoBackToMainMenu();
			break;
		}
		case enLibrariansMenuOptions::eUpdateLibrarian:
		{
			system("cls");
			_ShowUpdateLibrarianScreen();
			_GoBackToMainMenu();
			break;
		}
		case enLibrariansMenuOptions::eDeleteLibrarian:
		{
			system("cls");
			_ShowDeleteLibrarianScreen();
			_GoBackToMainMenu();
			break;
		}

		case enLibrariansMenuOptions::eFindLibrarian:
		{
			system("cls");
			_ShowFindLibrarianScreen();
			_GoBackToMainMenu();
			break;
		}

		case enLibrariansMenuOptions::eShowAllLibrariansHistory:
		{
			system("cls");
			_ShowAllLibrariansHistoryScreen();
			_GoBackToMainMenu();
			break;
		}
		case enLibrariansMenuOptions::eShowALibrarianHistory:
		{
			system("cls");
			_ShowALibrarianHistoryScreen();
			_GoBackToMainMenu();
			break;
		}
		case enLibrariansMenuOptions::eGoBackToMainMenu:
		{
			
			break;
		}

		}
	}


public:

	static void ShowMainLibrariansScreen()
	{
		system("cls");
		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::pLibrariansScreen))
			return;

		clsScreen::DrawScreenHeader("Librarians Screen");
		_PrintLibrariansMainMenu();
		_PerformeLibrariansOpions(_ReadOptions());

	}

};

