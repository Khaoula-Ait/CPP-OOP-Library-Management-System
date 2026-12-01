#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBook.h"
#include"clsStringInputValidation.h"
#include"clsNumberInputValidation.h"
#include"clsCharacterInputValidation.h"
using namespace std;

class clsAddNewBookSreen:protected clsScreen
{
private:


	static void _PrintBookCard(clsBook Book, string Title = "Book Card")
	{
		cout << "\n" << Title ;
		cout << "\n___________________________________\n";
		cout << "\nTitle            : " << Book.Title();
		cout << "\nGenre            : " << Book.Genre();
		cout << "\nAuthor           : " << Book.Author();
		cout << "\nEdition          : " << Book.Edition();
		cout << "\nPublisher        : " << Book.Publisher();
		cout << "\nPublishing Date  : " << clsDate::GetStringDate(Book.PublishingDate());
		cout << "\nNumber Of Pages  : " << Book.NumberOfPages();
		cout << "\nRatings          : " << Book.Rating() << "/5";
		cout << "\n___________________________________\n";

	}

	static clsBook _GetBookToAdd()
	{
		string Title = clsStringInputValidation::ReadString("\nEnter The Title For The Book That You Want To Add: ");
		string Edition = clsStringInputValidation::ReadString("\nEnter The Edition For This Book: ");

		while (clsBook::IsBookExist(Title, Edition))
		{
			cout << "\nBook With Title " << Title << " And edition: " << Edition << "Already Exist Try Again";
			Title = clsStringInputValidation::ReadString("\nEnter The Title For The Book That You Want To Add: ");
			Edition = clsStringInputValidation::ReadString("\nEnter The Edition For This Book: ");
		}

		return clsBook::GetEmptyObjectToAdd(Title, Edition);

	}

	static void _ReadUpdatedBookInfo(clsBook &Book)
	{
		Book.Genre(clsStringInputValidation::ReadString("\nEnter The Genra Of The Book: "));
		Book.Author(clsStringInputValidation::ReadString("\nEnter The Author Name: "));
		Book.Publisher(clsStringInputValidation::ReadString("\nEnter The Publisher Name: "));
		Book.PublishingDate(clsStringInputValidation::ReadString("\nEnter The Publishing Date {dd/mm/yyyy}: "));
		Book.NumberOfPages(clsNumberInputValidation<short>::ReadAPostiveNumber("\nEnter The Number Of Pages: "));
		Book.Rating(clsNumberInputValidation<float>::ReadANumberInRange(0, 5, "\nEnter The Ratings Of the Book from 0 o 5"));
	}

	static void _AddNewBook()
	{
		clsBook Book = _GetBookToAdd();
		cout << "\nOk Fill The Other info For The book: ";
		_ReadUpdatedBookInfo(Book);
		char MakeSure = clsCharacterInputValidation::YesOrNo("\nAre You Sure You Want To Add This Book To The System: ");
		if (toupper(MakeSure) == 'Y')
		{
			clsBook::enSaveResult SaveResult = Book.Save();

			switch (SaveResult)
			{
			case clsBook::enSaveResult::svSucceeded:
			{
				cout << "\nThe Book Is Added To The System Successfully :)";
				_PrintBookCard(Book);
				break;
			}

			case clsBook::enSaveResult::svFaildCuzObjectAlreadyExist:
			{
				cout << "\nError Adding Faild Cuz Book Already Exist In The Library System: ";
				break;
			}
			}
		}
		else
		{
			cout << "\nHmmm Ok ok ok ";
		}
	}

public:

	static void ShowAddNewBookScreen()
	{
		clsScreen::DrawScreenHeader("Add New Book Screen");
		_AddNewBook();
	}

};

