#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBook.h"
using namespace std;
class clsBooksListScreen:protected clsScreen
{
private:

	static void _PrintBookLine(clsBook Book)
	{
		cout << "\n" << clsUtil::Tabs(1) << "| " << setw(30) << left << Book.Title();
		cout << "| " << setw(18) <<Book.Genre();
		cout << "| " << setw(20) << Book.Author();
		cout << "| " << setw(10) << Book.Edition();
		cout << "| " << setw(25) <<Book.Publisher();
		cout << "| " << setw(10) << clsDate::GetStringDate(Book.PublishingDate());
		cout << "| " << setw(8) << Book.NumberOfPages();
		cout << "| " << setw(7) << Book.Rating();
	}


public:

	static void ShowBooksListScreen()
	{
		system("cls");

		vector<clsBook>vBooks = clsBook::GetBooksList();
		size_t NumberOfBooks = vBooks.size();

		string Subtitle = "  ( " + to_string(NumberOfBooks) + " ) Book(s)";

		clsScreen::DrawScreenHeader("Books List Screen",Subtitle);
		cout << "\n" << clsUtil::Tabs(1) << "___________________________________________________________________________________________________________________________________________________\n";
		cout << "\n" << clsUtil::Tabs(1) << "| " << setw(30) << left << "Title";
		cout << "| " << setw(18) << "Genre";
		cout << "| " << setw(20) << "Author";
		cout << "| " << setw(10) << "Edition";
		cout << "| " << setw(25) << "Publisher";
		cout << "| " << setw(10) << "Publi Date";
		cout << "| " << setw(8) << "Pages";
		cout << "| " << setw(7) << "Ratings";
		cout << "\n" << clsUtil::Tabs(1) << "___________________________________________________________________________________________________________________________________________________\n";

		if (NumberOfBooks == 0)
		{
			cout << "\n" << clsUtil::Tabs(3) << "Sorry There Is No Books In The Library ";
		}
		else
		{
			for (clsBook Book : vBooks)
			{
				_PrintBookLine(Book);
			}
		}
		cout << "\n" << clsUtil::Tabs(1) << "___________________________________________________________________________________________________________________________________________________\n";

	}




};

