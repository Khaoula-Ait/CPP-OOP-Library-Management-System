#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBook.h"
#include"clsStringInputValidation.h"
#include"clsNumberInputValidation.h"
#include"clsCharacterInputValidation.h"
using namespace std;
class clsUpdateBookScreen:protected clsScreen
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

	static clsBook _GetBookToUpdate()
	{
		string Title = clsStringInputValidation::ReadString("\nEnter The Title For The Book That You Want To Update: ");
		string Edition = clsStringInputValidation::ReadString("\nEnter The Edition For This Book: ");

		while (!clsBook::IsBookExist(Title, Edition))
		{
			cout << "\nBook With Title " << Title << " And edition: " << Edition << " Does Not Exist Try Again";
			Title = clsStringInputValidation::ReadString("\nEnter The Title For The Book That You Want To Update: ");
			Edition = clsStringInputValidation::ReadString("\nEnter The Edition For This Book: ");
		}

		return clsBook::Find(Title, Edition);

	}

	static void _ReadUpdatedBookInfo(clsBook& Book)
	{
		Book.Genre(clsStringInputValidation::ReadString("\nEnter The Genra Of The Book: "));
		Book.Author(clsStringInputValidation::ReadString("\nEnter The Author Name: "));
		Book.Publisher(clsStringInputValidation::ReadString("\nEnter The Publisher Name: "));
		Book.PublishingDate(clsStringInputValidation::ReadString("\nEnter The Publishing Date {dd/mm/yyyy}: "));
		Book.NumberOfPages(clsNumberInputValidation<short>::ReadAPostiveNumber("\nEnter The Number Of Pages: "));
		Book.Rating(clsNumberInputValidation<float>::ReadANumberInRange(0, 5, "\nEnter The Ratings Of the Book from 0 o 5: "));
	}

	static void _UpdateBook()
	{
		clsBook Book=_GetBookToUpdate();
		cout << "\nThe Book Is Found In the System: ";
		_PrintBookCard(Book);
		char MakeSure = clsCharacterInputValidation::YesOrNo("\nAre You Sure You Want To Update The Information Of This Book {Y/N}:  ");
		if (toupper(MakeSure) == 'Y')
		{
			cout << "\nOk Lets Update The Info";
			_ReadUpdatedBookInfo(Book);
			MakeSure = clsCharacterInputValidation::YesOrNo("\nAre You Sure You Want To Save the Updates {Y/N}:  ");
			if (toupper(MakeSure) == 'Y')
			{
				clsBook::enSaveResult SaveResult = Book.Save();
				switch (SaveResult)
				{
				case clsBook::enSaveResult::svSucceeded:
				{
					cout << "\nThe Updates are saved in the susytem; ";
					_PrintBookCard(Book);
				}
				case clsBook::enSaveResult::svFaildCuzEmptyObject:
				{
					cout << "\nUpdating faild cuz The book is not foud in the system:(";
					break;
				}
				}
			}
			else
			{
				cout << "\nhmmm ok";
			}
		}
		else
		{
			cout << "\nOk The Book Sill the Same:)";
		}

	}

public:

	
	static void ShowUpdateBookScreen()
	{
		clsScreen::DrawScreenHeader("Update Book Screen");
		_UpdateBook();
	}


};

