#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsNumberInputValidation.h"
#include"clsBooksListScreen.h"
#include"clsAddNewBookSreen.h"
#include"clsUpdateBookScreen.h"
#include"clsDeleteBookScreen.h"
#include"clsFindBookScreen.h"
using namespace std;

class clsBooksMainScreen:protected clsScreen
{
private:

	enum enBookMenuOptions{eShowBooksList=1,eAddNewBook=2,eUpdateBook=3,eDeleteBook=4,eFindBook=5,eGoBack=6};

	static void _GoBackToBooksMenu()
	{
		cout << "\nPress Any Key To Go Back To Books Menu Screen.........\n";
		system("pause>0");
		ShowBooksMainScreen();
	}

	static  enBookMenuOptions _ReadOption()
	{
		short Num = 0;
		Num = clsNumberInputValidation<short>::ReadANumberInRange(1, 6,"\n"+clsUtil::Tabs(6)+ "Chose what You want To do [1 To 6]: ");
		return (enBookMenuOptions)Num;
	}

	static void _PrintBooksMainMenu()
	{
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(8) << "\033[1m" << "Books Menu" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(6) << " [1] Show Books List.";
		cout << "\n" << clsUtil::Tabs(6) << " [2] Add New Book.";
		cout << "\n" << clsUtil::Tabs(6) << " [3] Update Book Info.";
		cout << "\n" << clsUtil::Tabs(6) << " [4] Delete Book.";
		cout << "\n" << clsUtil::Tabs(6) << " [5] Find Book.";
		cout << "\n" << clsUtil::Tabs(6) << " [6] Go Back To Main Menu Screen.";
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";

	}

	static void _ShowBooksListScreen()
	{
		//cout << "\nshow Books List Screen Will Be Here\n";
		clsBooksListScreen::ShowBooksListScreen();
	}

	static void _ShowAddNewBookScreen()
	{
		//cout << "\nAdd New Book Screen Will Be Here\n";
		clsAddNewBookSreen::ShowAddNewBookScreen();
	}

	static void _ShowUpdateBookScreen()
	{
		//cout << "\nUpdate Book Screen Will Be Here\n";
		clsUpdateBookScreen::ShowUpdateBookScreen();
	}

	static void _ShowDeleteBookScreen()
	{
		//cout << "\nDelete Book Screen Will Be Here\n";
		clsDeleteBookScreen::ShowDeleteBookScreen();
	}

	static void _ShowFindBookScreen()
	{
		//cout << "\nFind Book Screen Will Be Here\n";
		clsFindBookScreen::ShowFindBookScreen();
	}



	static void  _PerfomreMenuOption(enBookMenuOptions Option)
	{
		switch (Option)
		{
		case enBookMenuOptions::eShowBooksList:
		{
			system("cls");
			_ShowBooksListScreen();
			_GoBackToBooksMenu();
			break;
		}
		case enBookMenuOptions::eAddNewBook:
		{
			system("cls");
			_ShowAddNewBookScreen();
			_GoBackToBooksMenu();
			break;
		}
		case enBookMenuOptions::eUpdateBook:
		{
			system("cls");
			_ShowUpdateBookScreen();
			_GoBackToBooksMenu();
			break;
		}
		case enBookMenuOptions::eDeleteBook:
		{
			system("cls");
			_ShowDeleteBookScreen();
			_GoBackToBooksMenu();
			break;
		}
		case enBookMenuOptions::eFindBook:
		{
			system("cls");
			_ShowFindBookScreen();
			_GoBackToBooksMenu();
			break;
		}
		case enBookMenuOptions::eGoBack:
		{
			
		}

		}
	}

public:
	
	static void ShowBooksMainScreen()
	{
		system("cls");
		//if(clsScreen::DrawPermissionDeniedHeader(//Latter Add Permission))
		//	return;
		clsScreen::DrawScreenHeader("Books Screen");
		_PrintBooksMainMenu();
		_PerfomreMenuOption(_ReadOption());

	}

};

