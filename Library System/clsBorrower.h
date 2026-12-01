#pragma once
#include<iostream>
#include<fstream>
#include"clsPerson.h"
#include"clsString.h"
#include"clsPeriod.h"
#include"clsBook.h"
using namespace std;

string BorrowersFile = "Borrowers.txt";

string BorrowingRegiserFile = "CurrentBorrowingLogRegister.txt";

class clsBorrower:public clsPerson
{
private:
	enum enMode{ eEmpty = 1,eUpdate=2,eAddNew=3};

	enMode _Mode = eEmpty;
	string _AccountName = "";
	string _Password = "";

	//Flags
	//bool _MarkLateToReturn = false;
	bool _MarkForBlock = false;
	bool _MarkRestricted =false;
	bool _MarkForDelete = false;

	short _NumberOfCurrentBooksBorrowerd = 0;
	short _LateToReturnCounter = 0;//3 times =blocked


	
	static clsBorrower _ConvertFromLineToObjectBorrower(string Line, string Del = "#//#")
	{
		vector<string>vLine = clsString::Split(Line, Del);
		return clsBorrower(enMode::eUpdate, vLine[0], vLine[1], vLine[2], vLine[3], stoi(vLine[4]), clsDate(vLine[5]), vLine[6][0], vLine[7], vLine[8],(short)stoi(vLine[9]),(bool)stoi(vLine[10]));
	}

	static string _ConvertFromObjectBorrowerToLine(clsBorrower Borrower, string Del = "#//#")
	{
		string Line = "";
		Line += Borrower.FirstName() + Del;
		Line += Borrower.LastName() + Del;
		Line += Borrower.Email() + Del;
		Line += Borrower.PhoneNumber() + Del;
		Line += to_string(Borrower.Age()) + Del;
		Line += clsDate::GetStringDate(Borrower.Birthdate()) + Del;
		Line += Borrower.GetStringGender() + Del;
		Line += Borrower.AccountName() + Del;
		Line += Borrower.Password() + Del;
		Line +=to_string(Borrower.LateToReturnCounter()) + Del;
		Line += to_string(Borrower.IsBlocked());
		return Line;
	}

	static vector<clsBorrower>_LoadFromFileToVector(string FileName)
	{
		vector<string>vData = clsString::LoadDataFromFile(FileName);
		vector<clsBorrower>vBorrowers;

		for (string Line : vData)
		{
			vBorrowers.push_back(_ConvertFromLineToObjectBorrower(Line));
		}
		return vBorrowers;
	}

	static vector<clsBorrower>_LoadFromFileToVectorBlockedBorrowers(string FileName)
	{
		vector<string>vData = clsString::LoadDataFromFile(FileName);
		vector<clsBorrower>vBorrowers;

		for (string Line : vData)
		{
			vBorrowers.push_back(_ConvertFromLineToObjectBorrower(Line));
		}
		return vBorrowers;
	}
	static void _SaveDataToFile(vector<clsBorrower>vBorrowers, string FileName)
	{
		fstream MyFile;
		MyFile.open(FileName, ios::out);
		if (MyFile.is_open())
		{
			string Line = "";
			for (clsBorrower Borrower : vBorrowers)
			{
				if (!Borrower.MarkForDelete())
				{
					Line = _ConvertFromObjectBorrowerToLine(Borrower);
					MyFile << Line << "\n";
				}
				
			}
			MyFile.close();
		}
	}
	
	
	static clsBorrower _GetBorrowerObjectToAdd()
	{
		return clsBorrower(enMode::eAddNew, "", "", "", "", 0, clsDate::GetSystemDate(), 0, "", "");
	}


	void _AddNewBorrower()
	{
		clsString::AddNewLineToFile(BorrowersFile, _ConvertFromObjectBorrowerToLine(*this,"#//#"));
	}

	void _UpdateBorrowerInfo()
	{
		vector<clsBorrower>vBorrowers = _LoadFromFileToVector(BorrowersFile);

		for (clsBorrower &Borrower : vBorrowers)
		{
			if (Borrower.AccountName() == this->AccountName())
			{
				Borrower = *this;
				break;
			}
		}
		_SaveDataToFile(vBorrowers, BorrowersFile);
	}

	void _DeleteBorrower()
	{
		vector<clsBorrower>vBorrowers = _LoadFromFileToVector(BorrowersFile);

		for (clsBorrower& Borrower : vBorrowers)
		{
			if (Borrower.AccountName() == AccountName())
			{
				Borrower._MarkForDelete=true;
				break;
			}
		}
		_SaveDataToFile(vBorrowers, BorrowersFile);
	}

	static clsBorrower _GetEmptyBorrowerObject()
	{
		return clsBorrower(enMode::eEmpty, "", "", "", "", 0, clsDate::GetSystemDate(), 0, "", "");
	}

	static short _GetNumberOfCurrentBorrowedBooks(string AccountName, string BorrowingRegiserFile = "CurrentBorrowingLogRegister.txt")
	{
		short Counter = 0;
		vector<stBorrowingRecord>vRecord = _LoadFromFileToBorrowingRecordVector(BorrowingRegiserFile);
		for (stBorrowingRecord Record : vRecord)
		{
			if (Record.BorrowerAccountName == AccountName)
				Counter++;
		}
		return Counter;
	}

	static void _UpdateLateToReturnCounterForAllBorrowers()
	{
		short Counter = 0;
		vector<clsBorrower>vBorrowers = _LoadFromFileToVector(BorrowersFile);
		vector<stBorrowingRecord>vRecords = _LoadFromFileToBorrowingRecordVector(BorrowingRegiserFile);
		for (clsBorrower& Borrower : vBorrowers)
		{
			for (stBorrowingRecord Record : vRecords)
			{
				if (Borrower.AccountName() == Record.BorrowerAccountName)
				{
					if (clsDate::IsDate1AfterDate2(clsPeriod(Record.Period).GetDateTo(), clsDate()))
						Counter++;
				}
			}
			Borrower._LateToReturnCounter = Counter;
			if(Counter>3)Borrower.IsBlocked(true);
		}
		_SaveDataToFile(vBorrowers, BorrowersFile);
	}

	static void _UpdateBorrowersFiles(string BorrowersFile, string BlockedBorrowersFile)
	{
		vector<clsBorrower>vBorrowers = _LoadFromFileToVector(BorrowersFile);
		fstream MyFile;
		MyFile.open(BlockedBorrowersFile, ios::app | ios::out);
		if (MyFile.is_open())
		{
			for (clsBorrower& Borrower : vBorrowers)
			{
				if (Borrower.IsBlocked())
				{
					Borrower._MarkForDelete = true;
					MyFile << _ConvertFromObjectBorrowerToLine(Borrower);

				}
			}
		}
		_SaveDataToFile(vBorrowers, BorrowersFile);
	}


	void _UpdateRegisterBorrowingsFiles(clsBook Book,string CurrentBorrowingsRegister, string AllBorrowingsRegister)
	{
		vector<stBorrowingRecord>vRecord = _LoadFromFileToBorrowingRecordVector(CurrentBorrowingsRegister);
		fstream MyFile;
		MyFile.open(AllBorrowingsRegister, ios::app | ios::out);
		if (MyFile.is_open())
		{
			for (stBorrowingRecord &Record : vRecord)
			{
				if (Record.BookName == Book.Title() && Record.BorrowerAccountName == AccountName())
				{
					Record.MarkForDelete = true;
					string Line = _ConvertFromBorrowingRecordToLine(Record) + "#//#Return Date: " + clsDate::GetStringDate(clsDate());
					MyFile << Line<<"\n";
					_SaveBorrowingRecordsToFile(vRecord);
					MyFile.close();
					return;
				}
			}
			MyFile.close();


		}

	}

	void _Update()
	{
		_UpdateLateToReturnCounterForAllBorrowers();
		_UpdateBorrowersFiles(BorrowersFile, "Blocked Borrowers.txt");

	}

	// Borrowing shit
	struct  stBorrowingRecord
	{
		string Date = "";
		string LibrarianAccountName = "";
		string BorrowerAccountName = "";
		string BookName = "";
		string Period;
		bool MarkForDelete = false;
	};

	static stBorrowingRecord _ConvertFromLineToBorrowingRecord(string Line, string Del = "#//#")
	{
		stBorrowingRecord BorrowingRecord;
		vector<string>vLine = clsString::Split(Line, Del);
		BorrowingRecord.Date = vLine[0];
		BorrowingRecord.LibrarianAccountName = vLine[1];
		BorrowingRecord.BorrowerAccountName = vLine[2];
		BorrowingRecord.BookName = vLine[3];
		BorrowingRecord.Period = vLine[4];
		return BorrowingRecord;
	}

	static string _ConvertFromBorrowingRecordToLine(stBorrowingRecord BorrowingRecord, string Del = "#//#")
	{
		string Line = "";
		Line += BorrowingRecord.Date + Del;
		Line += BorrowingRecord.LibrarianAccountName + Del;
		Line += BorrowingRecord.BorrowerAccountName + Del;
		Line += BorrowingRecord.BookName + Del;
		Line += BorrowingRecord.Period;
		return Line;
	}

	static vector<stBorrowingRecord>_LoadFromFileToBorrowingRecordVector(string FileName)
	{
		{
			vector<string>vData = clsString::LoadDataFromFile(FileName);
			vector<stBorrowingRecord>BorrowingRecord;

			for (string Line : vData)
			{
				if(Line!="")
				BorrowingRecord.push_back(_ConvertFromLineToBorrowingRecord(Line));
			}
			return BorrowingRecord;
		}
	}

	static void _SaveBorrowingRecordsToFile(vector<stBorrowingRecord>vBorrowingRecord)
	{
		fstream MyFile;
		MyFile.open(BorrowingRegiserFile, ios::out);

		if (MyFile.is_open())
		{
			string Line = "";
			for (stBorrowingRecord Record : vBorrowingRecord)
			{
				if (!Record.MarkForDelete)
				{
					Line = _ConvertFromBorrowingRecordToLine(Record);
					MyFile << Line << "\n";
				}
			}
			MyFile.close();
		}
	}

	vector<stBorrowingRecord>_GetAllBorrowerBorrowings()
	{
		vector<stBorrowingRecord>vAllBorrowingRecords = _LoadFromFileToBorrowingRecordVector(BorrowingRegiserFile);
		vector<stBorrowingRecord>vBorrowerBorrowingsRecords;
		for (stBorrowingRecord Records : vAllBorrowingRecords)
		{
			if (Records.BorrowerAccountName == AccountName())
			{
				vBorrowerBorrowingsRecords.push_back(Records);
			}
		}
		return vBorrowerBorrowingsRecords;
	}

	clsPeriod _GetBorrowinPeriod(clsDate ToDay)
	{
		clsDate ReturnDate = clsDate::CalculateVacationReturnDate(ToDay, 15);
		return clsPeriod(ToDay,ReturnDate);
	}
	string _GetStringPeriod(clsPeriod Period)
	{
		return clsDate::GetStringDate(Period.GetDateFrom()) + "-" + clsDate::GetStringDate(Period.GetDateTo());
	}

	
	stBorrowingRecord _GetBorrowingRecord(clsBook Book)
	{
		stBorrowingRecord Record;
		
		Record.Date = clsDate::GetStringDate(clsDate(true),true);
		Record.Period = _GetStringPeriod(_GetBorrowinPeriod(clsDate()));
		Record.LibrarianAccountName = CurrentLibrarian.UserName();
		Record.BookName = Book.Title();
		Record.BorrowerAccountName = AccountName();
		return Record;
	}

	void _RegisterBorrowingRecord(stBorrowingRecord Record)
	{
		clsString::AddNewLineToFile(BorrowingRegiserFile, _ConvertFromBorrowingRecordToLine(Record));
	}


public:
	
	clsBorrower(enMode Mode,string FirstName,string LastName,string PhoneNumber,string Email,short Age,clsDate Date,short Gender,string AccountName,string Password,short LateToReturnCounter=0,bool IsBlocked=false)
		:clsPerson(FirstName,LastName,PhoneNumber,Email,Age,Date,Gender)
	{
		_Mode = Mode;
		_AccountName = AccountName;
		_Password = Password;
		_LateToReturnCounter = LateToReturnCounter;
		_MarkForBlock = IsBlocked;
		_MarkRestricted = Age< 18 ? true : false;
		_NumberOfCurrentBooksBorrowerd = _GetNumberOfCurrentBorrowedBooks(AccountName);

	}

	//Getters Setters

	bool IsEmpty()const
	{
		return (_Mode == enMode::eEmpty);
	}

	string AccountName()const
	{
		return _AccountName;
	}
	void AccountName(string AccountName)
	{
		_AccountName = AccountName;
	}

	string Password()const
	{
		return _Password;
	}
	void Password(string Password)
	{
		_Password = Password;
	}


	bool IsBlocked()const
	{
		return _MarkForBlock;
	}
	void IsBlocked(bool IsBlocked)
	{
		_MarkForBlock = IsBlocked;
	}

	bool IsRestricted()const
	{
		return _MarkRestricted;
	}

	bool MarkForDelete()const
	{
		return _MarkForDelete;
	}

	short NumberOfBorrowedBooks()const
	{
		return _NumberOfCurrentBooksBorrowerd;
	}

	short LateToReturnCounter()const
	{
		return _LateToReturnCounter;
	}

	static clsBorrower Find(string AccountName)
	{
		vector<clsBorrower>vBorrowers=_LoadFromFileToVector(BorrowersFile);

		for (clsBorrower Borrower : vBorrowers)
		{
			if (Borrower.AccountName() == AccountName)
			{
				return Borrower;
			}
		}

		vector<clsBorrower>vBlockedBorrowers = _LoadFromFileToVectorBlockedBorrowers("Blocked Borrowers.txt");
		
		for (clsBorrower Borrower : vBlockedBorrowers)
		{
			if (Borrower.AccountName() == AccountName)
			{
				return Borrower;
			}
		}

		
		return _GetEmptyBorrowerObject();

	}


	static clsBorrower Find(string AccountName,string Password)
	{
		vector<clsBorrower>vBorrowers = _LoadFromFileToVector(BorrowersFile);

		for (clsBorrower Borrower : vBorrowers)
		{
			if (Borrower.AccountName() == AccountName&&Borrower.Password()==Password)
			{
				return Borrower;
			}
		}

		vector<clsBorrower>vBlockedBorrowers = _LoadFromFileToVectorBlockedBorrowers("Blocked Borrowers.txt");

		for (clsBorrower Borrower : vBlockedBorrowers)
		{
			if (Borrower.AccountName() == AccountName && Borrower.Password() == Password)
			{
				return Borrower;
			}
		}


		return _GetEmptyBorrowerObject();

	}


	static bool IsBorrowerExist(string AccountNumber)
	{
		return !(Find(AccountNumber).IsEmpty());
	}

	static bool IsBorrowerBlocked(string AccountNumber)
	{
		return !(Find(AccountNumber).IsBlocked());
	}


	static vector<clsBorrower>GetBorrowersList()
	{
		return _LoadFromFileToVector(BorrowersFile);
	}

	

	enum enSaveResult{ svSucceeded=1,svFailedEmptyObject=2, svFailObjectAlreadyExist =3};

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::eEmpty:
			return enSaveResult::svFailedEmptyObject;

		case enMode::eAddNew:
		{
			if (IsBorrowerExist(AccountName()))
			{
				return enSaveResult::svFailObjectAlreadyExist;
			}
			else
			{
				_AddNewBorrower();
				this->_Mode = eUpdate;
				return enSaveResult::svSucceeded;
			}
		}

		case enMode::eUpdate:
		{
			_UpdateBorrowerInfo();
			return enSaveResult::svSucceeded;
		}

		}
	}

	bool Delete()
	{
		if (!IsBorrowerExist(AccountName()))
		{
			return false;
		}
		else
		{
			_DeleteBorrower();
			*this = _GetEmptyBorrowerObject();
			return true;

		}
	}

	
	
	static clsBorrower GetBorrowerObjectToAdd(string AccountName)
	{
		return clsBorrower(enMode::eAddNew, "", "", "", "", 0, clsDate::GetSystemDate(), 0, AccountName, "");
	}

	bool IsBorrowerLateToReturn()
	{
		vector<stBorrowingRecord>vAllBorrowerRecords = _GetAllBorrowerBorrowings();
		if (!vAllBorrowerRecords.empty())
		{
			for (stBorrowingRecord Record : vAllBorrowerRecords)
			{
				if (clsDate::IsDate1AfterDate2(clsPeriod(Record.Period).GetDateTo(), clsDate()))
						return true;
				
			}
		}
		return false;
	}

	bool Borrow(clsBook Book)
	{
		Book.NumberOfBooksInStock(Book.NumberOfBooksInStock()-1);
		_RegisterBorrowingRecord(_GetBorrowingRecord(Book));
		_NumberOfCurrentBooksBorrowerd++;
		_Update();
		return true;
	}

	bool IsAlreadyBorrowerd(clsBook Book)
	{
		vector<stBorrowingRecord>vRecords = _GetAllBorrowerBorrowings();
		for (stBorrowingRecord Record : vRecords)
		{
			if (Record.BookName == Book.Title())
				return true;
		}
		return false;
	}

	bool Return(clsBook Book)
	{
		Book.NumberOfBooksInStock(Book.NumberOfBooksInStock()+1);
		_NumberOfCurrentBooksBorrowerd--;
		_UpdateRegisterBorrowingsFiles(Book,BorrowingRegiserFile, "AllBorrowingRegister.txt");
		_Update();
		return true;
	}

};

