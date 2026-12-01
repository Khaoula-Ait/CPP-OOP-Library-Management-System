#pragma once
#include<iostream>
#include<vector>
#include<fstream>
#include"clsString.h"
#include"clsDate.h"

using namespace std;

string BooksFile = "Books.txt";

class clsBook
{
private:
	enum enMode { eEmpty = 1, eUpdate = 2, eAddNew = 3 };

	enMode _Mode = eUpdate;
	string _Title = "";
	string _Author = "";//Later Make it clsPerson :)
	string _Edition = "";
	string _Publisher = "";
	string _Genre = "";
	clsDate _PublishingDate = clsDate();
	short _NumberOfPages = 0;
	float _Ratings = 0;
	short _NumberOfBooksInStock = 0;

	//Flags
	bool _IsBookExistInStock =IsEmpty();
	bool _IsBookAvailable = (_NumberOfBooksInStock > 0) ? true : false;//Here checking if all the books are borrowed or no
	bool _MarkForDelete = false;
	bool _MarkForRestirction = false;// +18

	static clsBook _ConvertLineToObjectBook(string Line, string Del = "#//#")
	{
		vector<string>vLine = clsString::Split(Line, Del);

		return clsBook(enMode::eUpdate, vLine[0],vLine[1], vLine[2], vLine[3], vLine[4],stoi(vLine[5]), clsDate(vLine[6]), stof(vLine[7]),stoi(vLine[8]),_GetIsRestrictedFromLine(vLine[9]));
	}

	static string _ConvertObjectBookToLine(clsBook Book, string Del = "#//#")
	{
		string Line = "";
		Line += Book.Title() + Del;
		Line += Book.Genre() + Del;
		Line += Book.Author() + Del;
		Line += Book.Edition() + Del;
		Line += Book.Publisher() + Del;
		Line += to_string(Book.NumberOfPages()) + Del;
		Line += clsDate::GetStringDate(Book.PublishingDate()) + Del;
		Line += to_string(Book.Rating()) + Del;
		Line += to_string(Book._NumberOfBooksInStock)+Del;
		Line += _GetStringRestricted(Book.IsRestricted());
		return Line;
	}

	static vector<clsBook>_LoadDataFromFileToVector(string FileName)
	{
		vector<string>vFileLines = clsString::LoadDataFromFile(FileName);
		vector<clsBook>vBooks;
		for (string Line: vFileLines)
		{
			vBooks.push_back(_ConvertLineToObjectBook(Line,"#//#"));
		}
		return vBooks;
	}

	static void _SaveDataToFile(vector<clsBook>vBooks, string FileName)
	{
		fstream MyFile;
		MyFile.open(FileName, ios::out);
		if (MyFile.is_open())
		{
			string Line = "";
			for (clsBook Book : vBooks)
			{
				if (!Book._MarkForDelete)
				{
					Line = _ConvertObjectBookToLine(Book);
					MyFile << Line << "\n";
				}
			}
			MyFile.close();
		}
	}


	static clsBook _GetEmptyBookObject()
	{
		return clsBook(enMode::eEmpty, "", "", "", "", "", 0,clsDate(),0,0);
	}

	void _AddNewBook()
	{
		clsString::AddNewLineToFile(BooksFile, _ConvertObjectBookToLine(*this));
	}

	void _UpdateBook()
	{
		vector<clsBook>vBooks = _LoadDataFromFileToVector(BooksFile);

		for (clsBook &Book : vBooks)
		{
			if (Book.Title() == this->Title() && Book.Edition() == this->Edition())
			{
				Book = *this;
				break;
			}
		}
		_SaveDataToFile(vBooks, BooksFile);
	}

	void _DeleteBook()
	{
		vector<clsBook>vBooks = _LoadDataFromFileToVector(BooksFile);

		for (clsBook &Book : vBooks)
		{
			if (Book.Title() == this->Title() && Book.Edition() == this->Edition())
			{
				Book._MarkForDelete = true;
				break;
			}
		}
		_SaveDataToFile(vBooks, BooksFile);
	}

	// Formating 

	static const char* _GetStringRestricted(bool IsRestriced)
	{
		if (IsRestriced)
			return "Restricted";
		else
			return "Not Restricted";
	}
static	bool _GetIsRestrictedFromLine(string IsRestricted)
	{
		if (IsRestricted == "Restricted")
			return true;
		if (IsRestricted == "Not Restricted")
			return false;
	}


public:

	clsBook(int Mode, string Title,string Genre, string Author, string Edition, string Publisher,short NumberOfPages, clsDate PublishingDate,float Rating,short NumberOgBooksInStock,bool IsRestricted=false)
	{
		_Mode = (enMode)Mode;
		_Title = Title;
		_Genre = Genre;
		_Author = Author;
		_Edition = Edition;
		_Publisher = Publisher;
		_NumberOfPages = NumberOfPages;
		_Ratings = Rating;
		_PublishingDate = PublishingDate;
		_NumberOfBooksInStock = NumberOgBooksInStock;
		_MarkForRestirction = IsRestricted;
	}


	// Getter Setters

	bool IsEmpty()const
	{
		return (_Mode == enMode::eEmpty);
	}

	string Title()const
	{
		return _Title;
	}
	void Title(string Title)
	{
		_Title = Title;
	}

	string Author()const
	{
		return _Author;
	}
	void Author(string Author)
	{
		_Author = Author;
	}

	string Genre()const
	{
		return _Genre;
	}
	void Genre(string Genre)
	{
		_Genre = Genre;
	}

	string Edition()const
	{
		return _Edition;
	}
	void Edition(string Edition)
	{
		_Edition = Edition;
	}

	string Publisher()const
	{
		return _Publisher;
	}
	void Publisher(string Publisher)
	{
		_Publisher = Publisher;
	}

	clsDate PublishingDate()const
	{
		return _PublishingDate;
	}
	void PublishingDate(clsDate PublishingDate)
	{
		_PublishingDate = PublishingDate;
	}
	void PublishingDate(string PublishingDate)
	{
		_PublishingDate = clsDate::GetStringDate(PublishingDate);
	}	
	void PublishingDate(short Day,short Month,short Year)
	{
		_PublishingDate = clsDate(Day,Month,Year);
	}


	short NumberOfPages()const
	{
		return _NumberOfPages;
	}
	void NumberOfPages(short NumberOfPages)
	{
		_NumberOfPages = NumberOfPages;
	}


	float Rating()const
	{
		return _Ratings;
	}
	void Rating(float Rating)
	{
		_Ratings = Rating;
	}


	float NumberOfBooksInStock()const
	{
		return _NumberOfBooksInStock;
	}
	void NumberOfBooksInStock(float NumberOfBooksInStock)
	{
		_NumberOfBooksInStock = NumberOfBooksInStock;
	}

	bool IsBookAvailable()const
	{
		//use this to check if the library has said book but all the books are borrowrd :) if that make sense
		return _NumberOfBooksInStock > 0;
	}

	bool MarkForDelete()const
	{
		return _MarkForDelete;
	}

	bool IsRestricted()const
	{
		return _MarkForRestirction;
	}



	//Diffrent editions :)
	static vector<clsBook> FindBooksOfTitle(string Title)
	{
		vector<clsBook>vBooks = _LoadDataFromFileToVector(BooksFile);
		vector<clsBook>vBooksOfTitle;
		for (clsBook Book : vBooks)
		{
			if (clsString::UpperAllLettersInString(Book.Title()) == clsString::UpperAllLettersInString(Title))
			{
				vBooksOfTitle.push_back(Book);
			}
		}
		return vBooksOfTitle;
	}


	static clsBook Find(string Title,string Edition)
	{
		vector<clsBook>vBooks = _LoadDataFromFileToVector(BooksFile);

		for (clsBook Book : vBooks)
		{
			if (Book.Title() == Title && Book.Edition() == Edition)
			{
				return Book;
			}
		}
		return _GetEmptyBookObject();
	}


	static bool IsBookExist(string Title)
	{
		return !(FindBooksOfTitle(Title).empty());
	}

	static bool IsBookExist(string Title, string Edition)
	{
		return !((Find(Title, Edition)).IsEmpty());
	}

	static vector<clsBook>GetBooksList()
	{
		return _LoadDataFromFileToVector(BooksFile);
	}

	static clsBook GetEmptyObjectToAdd(string Title)
	{
		return clsBook(enMode::eAddNew, Title, "", "", "", "", 0, clsDate(), 0,0);
	}
	static clsBook GetEmptyObjectToAdd(string Title,string Edition)
	{
		return clsBook(enMode::eAddNew, Title, "", "", Edition, "", 0, clsDate(), 0,0);
	}
	enum enSaveResult{svSucceeded=1,svFaildCuzEmptyObject=2,svFaildCuzObjectAlreadyExist=3};

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::eEmpty:
		{
			return enSaveResult::svFaildCuzEmptyObject;
		}


		case enMode::eAddNew:
		{
			if (IsBookExist(Title(),Edition()))
			{
				return svFaildCuzObjectAlreadyExist;
			}
			else
			{
				_AddNewBook();

				this->_Mode = eUpdate;
				return svSucceeded;
			}

		}
		case enMode::eUpdate:
		{
			_UpdateBook();
			return svSucceeded;
		}
		

		}
	}


	bool Delete()
	{
		if (!IsBookExist(Title()))
		{
			return false;
		}
		_DeleteBook();
		*this = _GetEmptyBookObject();
		return true;
	}
};

