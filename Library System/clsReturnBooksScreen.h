#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBorrower.h"
#include"clsBook.h"
#include"clsStringInputValidation.h"
#include"clsCharacterInputValidation.h"
using namespace std;

class clsReturnBooksScreen :protected clsScreen
{
private:

	static clsBorrower _GetBorrower()
	{
		string AccountName = clsStringInputValidation::ReadString("\nEnter The Account Name For The Borrower: ");
		return clsBorrower::Find(AccountName);
	}

	static clsBook _GetBook()
	{
		string BookName = clsStringInputValidation::ReadString("\nEnetr The Name Of The Book That You Are Looking For: ");
		string Edition = clsStringInputValidation::ReadString("\nEnter The Edition For The Book That You Are Looking For:  ");
		return clsBook::Find(BookName, Edition);
	}

	static void _ReturnBook()
	{
		char TryAgain = 'N';
		do {
			clsBorrower Borrower = _GetBorrower();

			if (Borrower.IsEmpty())
			{
				cout << "\nThe Borrower With Account Name " << Borrower.AccountName() << "Does Not Exist In the Systen :(";
				return;

			}

			clsBook Book = _GetBook();
			if (Book.IsEmpty())
			{
				cout << "\nThe Book " << Book.Title() << "and Edition " << Book.Edition() << " Does Not Exist In This Library U did nit Borrow it from here:(";
				TryAgain = clsCharacterInputValidation::YesOrNo("\nDo You Want To Return A Diffrent book {Y/N}: ");
			}

			else 
			{
				if (Borrower.Return(Book))
				{
					cout << "\nReturn Secceeded Hope U enjoyed The Book :)";
				}
				else
				{
					cout << "\nReturn Faild :(";
				}
				TryAgain = clsCharacterInputValidation::YesOrNo("\nDo You Want To Try Again {Y/N}: ");
			}

		} while (toupper(TryAgain) == 'Y');

	}

public:

	static void ShowReturnBooksScreen()
	{
		clsScreen::DrawScreenHeader("Return Books Screnn");
		_ReturnBook();
	}


};

