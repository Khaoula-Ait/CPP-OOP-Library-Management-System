#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBook.h"
#include"clsStringInputValidation.h"
#include"clsCharacterInputValidation.h"
using namespace std;

class clsFindBookScreen:protected clsScreen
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

	static clsBook _GetBook()
	{
		string Title = clsStringInputValidation::ReadString("\nEnter The Title For The Book That You are looking for: ");
		string Edition = clsStringInputValidation::ReadString("\nEnter The Edition For This Book: ");

		
		return clsBook::Find(Title, Edition);

	}

	static void _FindBook()
	{
		clsBook Book = _GetBook();
		if (!Book.IsEmpty())
		{
			cout << "\nBook is found is the system: ";
			_PrintBookCard(Book);
		}
		else
			cout << "\nThe book that you are looking for does not exist";
		
	}

public:

	static void ShowFindBookScreen()
	{
		clsScreen::DrawScreenHeader("Find Book Screen");
		_FindBook();
	}

};

