#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBorrower.h"
using namespace std;

class clsShowBorrowersList:protected clsScreen
{
private:

	static void _PrintBorrowerLine(clsBorrower Borrower)
	{
		cout << "\n" << clsUtil::Tabs(2) << "| " << setw(20) << left << Borrower.FullName();
		cout << "| " << setw(30) <<Borrower.Email();
		cout << "| " << setw(15) <<Borrower.PhoneNumber();
		cout << "| " << setw(5) << Borrower.Age();
		cout << "| " << setw(7) << Borrower.GetStringGender();
		cout << "| " << setw(10) <<Borrower.AccountName();
		cout << "| " << setw(10) <<Borrower.Password();
	}


public:

	static void ShowBorrowersListScreen()
	{
		if (clsScreen::DrawPermissionDeniedHeader(clsLibrarian::pShowBorrowersList))
			return;

		vector<clsBorrower>vBorrowers = clsBorrower::GetBorrowersList();
		size_t NumberOfBorrowers = vBorrowers.size();
		string Subtitle = "     ( " + to_string(NumberOfBorrowers) + " ) Borrower(s)";

		clsScreen::DrawScreenHeader("Borrowers List Screen", Subtitle);

		cout << "\n" << clsUtil::Tabs(2) << "________________________________________________________________________________________________________________\n";
		cout << "\n" << clsUtil::Tabs(2)<<"| " << setw(20) << left << "Full Name";
		cout << "| " << setw(30) << "Email";
		cout << "| " << setw(15) << "Phone Number";
		cout << "| " << setw(5) << "Age";
		cout << "| " << setw(7) << "Gender";
		cout << "| " << setw(10) << "Acc Name";
		cout << "| " << setw(10) << "Password";
		cout << "\n" << clsUtil::Tabs(2) << "________________________________________________________________________________________________________________\n";

		if (NumberOfBorrowers == 0)
		{
			cout << "\n" << clsUtil::Tabs(4) << " Sorry There Is No Borrowers For Now :)";
		}
		else
		{
			for (clsBorrower Borrower : vBorrowers)
			{
				_PrintBorrowerLine(Borrower);
			}
		}
		cout << "\n" << clsUtil::Tabs(2) << "________________________________________________________________________________________________________________\n";


	}

};

