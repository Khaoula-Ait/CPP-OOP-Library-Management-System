#pragma once
#include<iostream>
#include<fstream>
#include"clsPerson.h"
#include"clsString.h"
using namespace std;


const string LibrarinsFile = "Librarians.txt";

class clsLibrarian:public clsPerson
{
public:

	enum enPermissions{pLibrariansScreen=1,pBorrowersScreen=2,pBooksStockScreen=4,pLibrrayAreasScreen=8,pShowBorrowersList=16,
	pAddNewBarrower=32,pUpdateBorrower=64,pDeleteBorrower=128,pFindBorrower=256,pBorrowersHistoryScreen=512,
	pBorrowScreen=1024,pLibrarianListScreen=2048,pAddNewLibrarianScreen=4096,pUpdateLibrarianScreen=8192
		,pDeleteLibrarianScreen=16384,pLibrarianHistory=32768,pFindLibrarian=65536,pNon=0,pAll=-1};

private:

	enum enMode { eEmpty = 1, eAddNew = 2, eUpdate = 3 };
	enMode _Mode = enMode::eEmpty;

	enPermissions _Permission = enPermissions::pNon;
	string _UserName = "";
	string _Password = "";

	bool _MarkForDelete = false;

	static clsLibrarian _ConvertFromLineToObjectLibrarian(string Line, string Del = "#//#")
	{
		vector<string>vLine = clsString::Split(Line, Del);
		return clsLibrarian(clsLibrarian::eUpdate,vLine[0], vLine[1], vLine[2], vLine[3],stoi(vLine[4]), clsDate(vLine[5]),vLine[6][0], vLine[7],vLine[8], stoi(vLine[9]));
	}

	static string _ConvertFromOdjectLibrarianToLine(clsLibrarian Librarian, string Del = "#//#")
	{
		string Line = "";
		Line += Librarian.FirstName() + Del;
		Line += Librarian.LastName() + Del;
		Line += Librarian.Email() + Del;
		Line += Librarian.PhoneNumber() + Del;
		Line += to_string(Librarian.Age()) + Del;
		Line += clsDate::GetStringDate(Librarian.Birthdate()) + Del;
		Line += Librarian.GetStringGender() + Del;
		Line += Librarian.UserName() + Del;
		Line += Librarian.Password() + Del;
		Line += to_string(Librarian.Permissions());
		return Line;

	}

	static void _SaveDataToFile(vector<clsLibrarian>vLibrarians, string FileName)
	{
		fstream MyFile;
		MyFile.open(FileName, ios::out);
		if (MyFile.is_open())
		{
			string Line = "";
			for (clsLibrarian CurrentLibrarian : vLibrarians)
			{
				if (!CurrentLibrarian.MarkForDelete())
				{
					Line = _ConvertFromOdjectLibrarianToLine(CurrentLibrarian);
					MyFile << Line << "\n";
				}
			}
			MyFile.close();
		}
		
	}

	static vector<clsLibrarian>_LoadDataFromFileToVector(string FileName = "Librarian.txt")
	{
		vector<string>vFile = clsString::LoadDataFromFile(FileName);
		vector<clsLibrarian>vLibrarians;
		for (string Line : vFile)
		{
			vLibrarians.push_back(_ConvertFromLineToObjectLibrarian(Line));
		}
		return vLibrarians;
	}


	static clsLibrarian _GetEmptyObject()
	{
		return clsLibrarian(enMode::eEmpty, "", "", "", "",0,clsDate(),0,"","", 0);
	}
	

	static void _AddNewLibrarian(clsLibrarian CurrentLibrarian)
	{
		clsString::AddNewLineToFile(LibrarinsFile,_ConvertFromOdjectLibrarianToLine(CurrentLibrarian,"#//#"));
	}

	void _UpdateLibrarianInfo()
	{
		vector<clsLibrarian>vLibrarians = _LoadDataFromFileToVector(LibrarinsFile);

		for (clsLibrarian& CurrentLibrarian : vLibrarians)
		{
			if (CurrentLibrarian.UserName() ==this->UserName())
			{
				CurrentLibrarian = *this;
				break;
			}
		}
		_SaveDataToFile(vLibrarians, LibrarinsFile);
	}

	void _DeleteLibrarian()
	{
		vector<clsLibrarian>vLibrarians = _LoadDataFromFileToVector(LibrarinsFile);

		for (clsLibrarian& CurrentLibrarian : vLibrarians)
		{
			if (CurrentLibrarian.UserName() == this->UserName())
			{
				CurrentLibrarian._MarkForDelete = true;
				this->_MarkForDelete = true;
				break;
			}
		}
		_SaveDataToFile(vLibrarians, LibrarinsFile);

	}

public:

	clsLibrarian(int Mode, string FirstName, string LastName, string Email, string PhoneNumber, string UserName, string Password, int Permission)
	:clsPerson(FirstName,LastName,Email,PhoneNumber)
	{
		_Mode = (enMode)Mode;
		_Permission = enPermissions(Permission);
		_UserName = UserName;
		_Password = Password;
	}
	clsLibrarian(int Mode, string FirstName, string LastName, string Email, string PhoneNumber, short Age,clsDate Date,char Gender, string UserName, string Password, int Permission)
		:clsPerson(FirstName, LastName, Email, PhoneNumber, Age, Date,Gender)
	{
		_Mode = (enMode)Mode;
		_Permission = enPermissions(Permission);
		_UserName = UserName;
		_Password = Password;
	}
	//Setters  Getters

	bool IsEmpty()const
	{
		return _Mode == enMode::eEmpty;
	}

	bool MarkForDelete()
	{
		return _MarkForDelete;
	}

	string UserName()const
	{
		return _UserName;
	}
	void UserName(string UserName)
	{
		_UserName = UserName;
	}

	string Password()const
	{
		return _Password;
	}
	void Password(string Password)
	{
		_Password = Password;
	}

	int Permissions()const
	{
		return (int)_Permission;
	}
	void Permissions(int Permissions)
	{
		_Permission = (enPermissions)Permissions;
	}

	static clsLibrarian Find(string UserName)
	{
		vector<clsLibrarian>vLibrarians = _LoadDataFromFileToVector(LibrarinsFile);
		for (clsLibrarian CurrentLibrarian : vLibrarians)
		{
			if (UserName == CurrentLibrarian.UserName())
			{
				return CurrentLibrarian;
			}
		}
		return _GetEmptyObject();

	}

	static clsLibrarian Find(string UserName, string Password)
	{
		vector<clsLibrarian>vLibrarians = _LoadDataFromFileToVector(LibrarinsFile);
		for (clsLibrarian CurrentLibrarian : vLibrarians)
		{
			if (UserName == CurrentLibrarian.UserName() && Password == CurrentLibrarian.Password())
			{
				return CurrentLibrarian;
			}
		}
		return _GetEmptyObject();
	}

	static bool IsLibrarianExist(string UserName)
	{
		return !(Find(UserName).IsEmpty());
	}


	enum enSaveResult{svSecceeded=1,svFailObjectAlreadyExist=2,svFaildOjectIsEmpty=3};

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::eAddNew:
		{
			if (IsLibrarianExist(UserName()))
			{
				return enSaveResult::svFailObjectAlreadyExist;
			}
			else
			{
				_AddNewLibrarian(*this);
				this->_Mode = eUpdate;
				return enSaveResult::svSecceeded;
			}
		}

		case enMode::eUpdate:
		{
			if (IsEmpty())
			{
				return enSaveResult::svFaildOjectIsEmpty;

			}

			_UpdateLibrarianInfo();
			return enSaveResult::svSecceeded;
		}
		}
	}

	bool Delete()
	{
		if (!IsLibrarianExist(UserName()))
			return false;
		else
		{
			_DeleteLibrarian();
			*this = _GetEmptyObject();
			return true;
		}
	}


	 bool CheckScreenPermission(enPermissions ScreenPermission)
	{
		if (this->Permissions() == pAll)
			return true;
		if ((this->Permissions() & ScreenPermission)== ScreenPermission)
			return true;
		return false;
	}

	

	static clsLibrarian GetLibrarianToAdd(string UserName)
	{
		return clsLibrarian(enMode::eAddNew, "", "", "", "", 0, clsDate::GetSystemDate(), 0, UserName, "", 0);
	}
	static vector<clsLibrarian>GetLibrrariansList()
	{
		return _LoadDataFromFileToVector(LibrarinsFile);
	}

};

