#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBook.h"
#include"clsStringInputValidation.h"
#include"clsCharacterInputValidation.h"
using namespace std;

class clsDeleteBookScreen:protected clsScreen
{
private:

	static void _PrintBookCard(clsBook Book, string Title = "Book Card")
	{
		cout << "\n" << Title;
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

	static clsBook _GetBookToDelete()
	{
		string Title = clsStringInputValidation::ReadString("\nEnter The Title For The Book That You Want To Delete: ");
		string Edition = clsStringInputValidation::ReadString("\nEnter The Edition For This Book: ");

		while (!clsBook::IsBookExist(Title, Edition))
		{
			cout << "\nBook With Title " << Title << " And edition: " << Edition << " Does Not Exist Try Again";
			Title = clsStringInputValidation::ReadString("\nEnter The Title For The Book That You Want To Delete: ");
			Edition = clsStringInputValidation::ReadString("\nEnter The Edition For This Book: ");
		}

		return clsBook::Find(Title, Edition);

	}

	static void _DeleteBook()
	{
		clsBook Book = _GetBookToDelete();
		cout << "\nThe book is found in system: ";
		_PrintBookCard(Book);

		char MakeSure = clsCharacterInputValidation::YesOrNo("\nAre you sure you want to delete this book from the system {Y/N}: ");
		if (toupper(MakeSure) == 'Y')
		{
			if (Book.Delete())
			{
				cout << "\nBook Deleted Successfully:)";
				_PrintBookCard(Book,"Deleted Book info");
			}
			else
			{
				cout << "\nError Delete faild cuz book is not found in the system";
				
			}

		}
		else
		{
			cout << "\nOk Hmmmm";
		}

	}

public:

	static void ShowDeleteBookScreen()
	{
		clsScreen::DrawScreenHeader("Delete Book Screen");
		_DeleteBook();
	}

};

