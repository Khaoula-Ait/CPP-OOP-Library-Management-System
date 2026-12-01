#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBorrower.h"
#include"clsBook.h"
#include"clsStringInputValidation.h"
#include"clsCharacterInputValidation.h"
using namespace std;

class clsBorrowScreen:protected clsScreen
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

	static void _Borrow()
	{
		char TryAgain = 'N';
		do {
			clsBorrower Borrower = _GetBorrower();

			if (Borrower.IsEmpty())
			{
				cout << "\nThe Borrower With Account Name " << Borrower.AccountName() << "Does Not Exist In the Systen :(";
				return;

			}

			if (Borrower.IsBlocked())
			{
				cout << "\nThe Borrower With Account Name: " << Borrower.AccountName() << " Is Blocked From The Library :)";
				return;
			}

			 
			
				if (Borrower.NumberOfBorrowedBooks() >= 3)
				{
					cout << "\nYou Already Borrowed 3 Books Which is the limit ;)";
					return;
				}
				if (Borrower.IsBorrowerLateToReturn())
				{
					cout << "\nYou Are are late to return a Book You Need to Return the book Before You Can Borrow :)";
					return;
				}

				clsBook Book = _GetBook();
				if (Book.IsEmpty())
				{
					cout << "\nThe Book " << Book.Title()<<"and Edition "<<Book.Edition()<<" Does Not Exist : (";
					TryAgain = clsCharacterInputValidation::YesOrNo("\nDo You Want To Borrow A Diffrent book {Y/N}: ");
				}
				
				else if (Borrower.IsAlreadyBorrowerd(Book))
				{
					cout << "\nYou Already Borrowed The Book And Didn't Return It Yet";
					TryAgain = clsCharacterInputValidation::YesOrNo("\nDo You Want To Borrow A Diffrent book {Y/N}: ");
				}

				else
				{
					if (Borrower.Borrow(Book))
					{
						cout << "\nOk Here Is The Book :)";
					}
					else
					{
						cout << "\nBorrowing Fialed :(";
					}
	
				TryAgain = clsCharacterInputValidation::YesOrNo("\nDo You Want To Try Again {Y/N}: ");

				}

		} while (toupper(TryAgain) == 'Y');

	}

public:
 
	static void ShowBorrowScreen()
	{
		clsScreen::DrawScreenHeader("Borrow Screen");
		_Borrow();
	}

};

