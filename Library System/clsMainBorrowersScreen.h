#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsShowBorrowersList.h"
#include"clsAddNewBorrowerScreen.h"
#include"clsUpdateBorrowerScreen.h"
#include"clsDeleteBorrowerScreen.h"
#include"clsFindBorrowerScreen.h"
#include"clsBorrowScreen.h"
#include"clsReturnBooksScreen.h"
using namespace std;

class clsMainBorrowersScreen:protected clsScreen
{
private:

	enum enBorrowersScreenOptions{eShowBorrowersList=1,eAddNewBorrower=2,eUpdateBorrower=3,eDeleteBorrower=4,
	eFindBorrower=5,eBorrow=6,eReturn=7,eShowAllBorrowersHistory=8,eShowABorrowerHistory=9,eGoBackToMainMenu=10};

	static void _GoBackToBorrowersMenu()
	{
		cout << "\nPress Any Key To Go Back To Borrowers Menu Screen.....\n";
		system("pause>0");
		ShowMainBorrwersScreen();
	}

	static enBorrowersScreenOptions _ReadOption()
	{
		short Num = 0;
		Num = clsNumberInputValidation<short>::ReadANumberInRange(1, 10,"\n"+clsUtil::Tabs(6) + "Choose What You Want To Do [1 To 10]: ");
		return (enBorrowersScreenOptions)Num;
	}

	static void _PrintBorrowersMenu()
	{
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(8) << "\033[1m" << "Main Menu" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(6) << " [1]  Show Borrowers List.";
		cout << "\n" << clsUtil::Tabs(6) << " [2]  Add New Borrower.";
		cout << "\n" << clsUtil::Tabs(6) << " [3]  Update Borrower.";
		cout << "\n" << clsUtil::Tabs(6) << " [4]  Delete Borrower.";
		cout << "\n" << clsUtil::Tabs(6) << " [5]  Find Borrower.";
		cout << "\n" << clsUtil::Tabs(6) << " [6]  Borrow.";
		cout << "\n" << clsUtil::Tabs(6) << " [7]  Return.";
		cout << "\n" << clsUtil::Tabs(6) << " [8]  Show All Borrowers History.";
		cout << "\n" << clsUtil::Tabs(6) << " [9]  Show A Borrower History.";
		cout << "\n" << clsUtil::Tabs(6) << " [10] Go Back To Main Menu.";
		cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "===============================================\n" << "\033[0m";
}

	static void _ShowBorrowersListScreen()
	{
		//cout << "\nBorrowers List Screen Will Be Here\n";
		clsShowBorrowersList::ShowBorrowersListScreen();
	}

	static void _ShowAddNewBorrowerScreen()
	{
		//cout << "\nAdd New Borrower Screen Will Be Here\n";
		clsAddNewBorrowerScreen::ShowAddNewBorrowerScreen();
	}

	static void _ShowUpdateBorrowerScreen()
	{
		//cout << "\nUpdate Borrower Screen Will Be Here\n";
		clsUpdateBorrowerScreen::ShowUpdateBorrowerScreen();
	}

	static void _ShowDeleteBorrowerScreen()
	{
		//cout << "\nDelete Borrower Screen Will Be Here\n";
		clsDeleteBorrowerScreen::ShowDeleteBorrowerScreen();
	}

	static void _ShowFindBorrowerScreen()
	{
		//cout << "\nFind Borrower Screen Will Be Here\n";
		clsFindBorrowerScreen::ShowFindBorrowerScreen();
	}

	static void _ShowBorrowScreen()
	{
		//cout << "\nBorrow Screen Will Be Here\n";
		clsBorrowScreen::ShowBorrowScreen();
	}

	static void _ShowReturnScreen()
	{

		clsReturnBooksScreen::ShowReturnBooksScreen();
	}


	static void _ShowABorrowerHistoryScreen()
	{
		cout << "\nBorrower History Screen Will Be Here\n";
	}

	static void _ShowAllBorrowerHistoryScreen()
	{
		cout << "\nAll Borrowers History Screen Will Be Here\n";
	}

	static void _PerformeBorrowersScreenOptions(enBorrowersScreenOptions Option)
	{
		switch (Option)
		{
		case enBorrowersScreenOptions::eShowBorrowersList:
			{
			system("cls");
			_ShowBorrowersListScreen();
			_GoBackToBorrowersMenu();
			break;
			}
		case enBorrowersScreenOptions::eAddNewBorrower:
		{
			system("cls");
			_ShowAddNewBorrowerScreen();
			_GoBackToBorrowersMenu();
			break;
		}
		case enBorrowersScreenOptions::eUpdateBorrower:
		{
			system("cls");
			_ShowUpdateBorrowerScreen();
			_GoBackToBorrowersMenu();
			break;
		}
		case enBorrowersScreenOptions::eDeleteBorrower:
		{
			system("cls");
			_ShowDeleteBorrowerScreen();
			_GoBackToBorrowersMenu();
			break;
		}
		case enBorrowersScreenOptions::eFindBorrower:
		{
			system("cls");
			_ShowFindBorrowerScreen();
			_GoBackToBorrowersMenu();
			break;
		}
		case enBorrowersScreenOptions::eBorrow:
		{
			system("cls");
			_ShowBorrowScreen();
			_GoBackToBorrowersMenu();
			break;
		}
		case enBorrowersScreenOptions::eReturn:
		{
			system("cls");
			_ShowReturnScreen();
			_GoBackToBorrowersMenu();
			break;
		}
		case enBorrowersScreenOptions::eShowABorrowerHistory:
		{
			system("cls");
			_ShowABorrowerHistoryScreen();
			_GoBackToBorrowersMenu();
			break;
		}
		case enBorrowersScreenOptions::eShowAllBorrowersHistory:
		{
			system("cls");
			_ShowAllBorrowerHistoryScreen();
			_GoBackToBorrowersMenu();
			break;
		}
		case enBorrowersScreenOptions::eGoBackToMainMenu:
		{
			break;
		}

		}

	}
public:

	static void ShowMainBorrwersScreen()
	{
		system("cls");
		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::pBorrowersScreen))
			return;

		clsScreen::DrawScreenHeader("Borrowers Screen");
		_PrintBorrowersMenu();
		_PerformeBorrowersScreenOptions(_ReadOption());
		
	}

};

