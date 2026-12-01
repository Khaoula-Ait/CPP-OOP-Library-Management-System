#pragma once
#pragma warning (disable :4996)
#include<iostream>
#include<ctime>
#include<vector>
#include<iomanip>
#include"clsString.h"
#include"clsDate.h"

using namespace std;
//
//bool clsDate::_ValidYearOrWarn(short Year)
//{
//	if (Year < 0)
//	{
//		cout << "\nThe Year Is Negative :(";
//		return false;
//	}
//	return true;
//}
//
//bool clsDate::_ValidateDateOrWarn(short Day,short Month,short Year)
//{
//	if (!IsValid(Day,Month,Year))
//	{
//		cout << "\n[!] Date Is Invalid. Fix it first.";
//		return false;
//	}
//	return true;
//}
// bool clsDate::_ValidateDateOrWarn(clsDate Date)
//{
//	if (!Date.IsValid())
//	{
//		cout << "\n[!] Date Is Invalid. Fix it first.";
//		return false;
//	}
//	return true;
//}


	clsDate::clsDate(bool FullDate)
	{
		*this = GetSystemDate(FullDate);
	}

	clsDate::clsDate(string SDate, bool FullDate)
	{
		vector<string> vDate;
		
		short Hours = 0, Minutes = 0, Seconds = 0, Day = 0, Month = 0, Year = 0;
		if (FullDate)
		{
			vector<string>vFullDate = clsString::Split(SDate, "-");
			if (vFullDate.size() != 2)
			{
				_MarkInvaidDate = true;
				_Second = _Minute = _Hour = _Day = _Month = _Year = 0;
				return;
			}
			vector<string>vTime = clsString::Split(vFullDate[1], ":");
			vDate = clsString::Split(vFullDate[0], "/");

			if (vTime.size() != 3 || vDate.size() != 3)
			{
				_MarkInvaidDate = true;
				_Second = _Minute = _Hour = _Day = _Month = _Year = 0;
				return;

			}

			Hours = stoi(vTime[0]);
			Minutes = stoi(vTime[1]);
			Seconds = stoi(vTime[2]);

		}
		else
		{
			vDate = clsString::Split(SDate, "/");
			if (vDate.size() != 3)
			{
				_MarkInvaidDate = true;
				_Second = _Minute = _Hour = _Day = _Month = _Year = 0;
				return;

			}
		}
		Day = stoi(vDate[0]);
		Month = stoi(vDate[1]);
		Year = stoi(vDate[2]);
		
		if (!clsDate(Seconds, Minutes, Hours, Day, Month, Year).IsValid())
		{
			_MarkInvaidDate = true;
			_Second = _Minute = _Hour = _Day = _Month = _Year = 0;
			return;
		}
		else
		{
			_MarkInvaidDate = false;
			if (FullDate)
			{
				_Second = Seconds;
				_Minute = Minutes;
				_Hour = Hours;
			}
			_Day = Day;
			_Month = Month;
			_Year = Year;
		}
	}

	clsDate::clsDate(short Day, short Month, short Year)
	{
		
		if (!IsValid(Day,Month,Year))
		{
			_MarkInvaidDate = true;
			_Second = _Minute = _Hour = _Day = _Month = _Year = 0;
			return;
		}
		else
		{
			_Day = Day;
			_Month = Month;
			_Year = Year;
		}
	}
	
	clsDate::clsDate(short Second, short Minute, short Hour, short Day, short Month, short Year)
	{
		
		if (!IsValid(Second,Minute,Hour,Day,Month,Year))
		{
			_MarkInvaidDate = true;
			_Second = _Minute = _Hour = _Day = _Month = _Year = 0;
			return;
		}
		else
		{
			
			_Second = Second;
			_Minute = Minute;
			_Hour = Hour;
			_Day = Day;
			_Month = Month;
			_Year = Year;
		}
	}

	clsDate::clsDate(short NumberOfDaysFromTheBegginningOfTheYear, short Year)
	{
		*this = GetDateFromDayOrderInYear(NumberOfDaysFromTheBegginningOfTheYear, Year);
	}

	clsDate clsDate::GetSystemDate(short FullDate)
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		short Year = 0, Month = 0, Day = 0;

		Day = now->tm_mday;
		Month = now->tm_mon + 1;
		Year = now->tm_year + 1900;
		if (!FullDate)
			return clsDate(Day, Month, Year);
		short Second = 0, Minute = 0, Hour = 0;
		Second = now->tm_sec;
		Minute = now->tm_min;
		Hour = now->tm_hour;
		return clsDate(Second, Minute, Hour, Day, Month, Year);
	}


	short clsDate::Second()
	{
		return clsDate::_Second;
	}
	void clsDate::Second(short Second)
	{
		clsDate::_Second = Second;
	}

	short clsDate::Minute()
	{
		return clsDate::_Minute;
	}
	void clsDate::Minute(short Minute)
	{
		clsDate::_Minute = Minute;
	}

	short clsDate::Hour()
	{
		return clsDate::_Hour;
	}
	void clsDate::Hour(short Hour)
	{
		clsDate::_Hour = Hour;
	}

	short clsDate::Day()
	{
		return clsDate::_Day;
	}
	void clsDate::Day(short Day)
	{
		clsDate::_Day = Day;
	}

	short clsDate::Month()
	{
		return clsDate::_Month;
	}
	void clsDate::Month(short Month)
	{
		clsDate::_Month = Month;
	}

	short clsDate::Year()
	{
		return clsDate::_Year;
	}
	void clsDate::Year(short Year)
	{
		clsDate::_Year = Year;
	}



	bool clsDate::IsALeapYear(short Year)
	{
		//if (!_ValidYearOrWarn(Year)) return -1;
		return (Year % 4 == 0) || (Year % 400 == 0 && Year % 100 == 0);
	}
	 bool clsDate::IsLeapYear(clsDate Date)
	{
		// if (!_ValidateDateOrWarn(Date))	 return -1;
		 

		return (Date._Year % 4 == 0) || (Date._Year % 400 == 0 && Date._Year && 100 == 0);
	}
	bool clsDate::IsaLeapYear()
	{
		return clsDate::IsALeapYear(this->_Year);
	}

	bool clsDate::IsValid(short Day, short Month, short Year)
	{
		if (Year < 0)
			return false;
		if (Month < 0 || Month>12)
			return false;
		if (Day<0 || Day> clsDate::GetTheNumberOfDaysInMonth(Month, Year))
			return false;

		return true;
	}
	bool clsDate::IsValid(short Second, short Minute, short Hour, short Day, short Month, short Year)
	{
		if (Second < 0 || Second>59)
			return false;
		if (Minute < 0 || Minute>59)
			return false;
		if (Hour < 0 || Hour>23)
			return false;
		if (Year < 0)
			return false;
		if (Month < 0 || Month>12)
			return false;
		if (Day<0 || Day> clsDate::GetTheNumberOfDaysInMonth(Month, Year))
			return false;

		return true;
	}
	
	bool clsDate::IsValid(clsDate Date)
	{
		
		if (Date.Year() < 0)
			return false;
		if (Date.Month() < 0 || Date.Month() > 12)
			return false;

		if (Date.Day() < 0 || Date.Day() > clsDate::GetTheNumberOfDaysInMonth(Date))
			return false;
		return true;
	}
	bool clsDate::IsValid()
	{
		return clsDate::IsValid(*this);
	}

	float clsDate::GetTheNumberOfWeeksInYear(short Year)
	{
		//if (!_ValidYearOrWarn(Year)) return -1;
		return (float)(clsDate::GetTheNumberOfDaysInAYear(Year) / 7);
	}
	float clsDate::GetTheNumberOfWeeksInYear(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;
		return (float)(clsDate::GetTheNumberOfWeeksInYear(Date._Year));
	}
	float clsDate::GetTheNumberOfWeeksInYear()
	{
		return clsDate::GetTheNumberOfWeeksInYear(this->_Year);
	}



	short clsDate::GetTheNumberOfDaysInAYear(short Year)
	{
		//if (!_ValidYearOrWarn(Year)) return-1;
		return (clsDate::IsALeapYear(Year) ? 366 : 365);
	}
	short clsDate::GetTheNumberOfDaysInAYear(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;
		return (clsDate::IsALeapYear(Date._Year) ? 366 : 365);
	}
	short clsDate::GetTheNumberOfDaysInAYear()
	{
		return clsDate::GetTheNumberOfDaysInAYear(this->_Year);
	}

	short clsDate::GetTheNumberOfHoursInAYear(short Year)
	{
		//if (!_ValidYearOrWarn(Year))return-1;
		return clsDate::GetTheNumberOfDaysInAYear(Year) * 24;
	}
	short clsDate::GetTheNumberOfHoursInAYear(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;
		return clsDate::GetTheNumberOfDaysInAYear(Date._Year) * 24;
	}
	short clsDate::GetTheNumberOfHoursInAYear()
	{
		return clsDate::GetTheNumberOfHoursInAYear(this->_Year);
	}

	short clsDate::GetTheNumberOfMinutesInAYear(short Year)
	{

		//if (!_ValidYearOrWarn(Year))return-1;
		return clsDate::GetTheNumberOfHoursInAYear(Year) * 60;
	}
    short clsDate::GetTheNumberOfMinutesInAYear(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;
		return clsDate::GetTheNumberOfHoursInAYear(Date._Year) * 60;
	}
	short clsDate::GetTheNumberOfMinutesInAYear()
	{
		return clsDate::GetTheNumberOfMinutesInAYear(this->_Year);
	}


	short clsDate::GetTheNumberOfSecondsInAYear(short Year)
	{

		//if (!_ValidYearOrWarn(Year))return-1;
		return clsDate::GetTheNumberOfMinutesInAYear(Year) * 60;
	}
	short clsDate::GetTheNumberOfSecondsInAYear(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;
		return clsDate::GetTheNumberOfMinutesInAYear(Date._Year) * 60;
	}
	short clsDate::GetTheNumberOfSecondsInAYear()
	{
		return clsDate::GetTheNumberOfSecondsInAYear(this->_Year);
	}

	short clsDate::GetTheNumberOfDaysInMonth(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;
		if (Date._Month < 1 || Date._Month>12)
			return 0;
		short NumDays[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		return (Date._Month == 2 ? clsDate::IsALeapYear(Date._Year) ? 29 : 28 : NumDays[Date._Month - 1]);
	}
	short clsDate::GetTheNumberOfDaysInMonth(short Month, short Year)
	{

		short NumDays[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		return (Month == 2 ? clsDate::IsALeapYear(Year) ? 29 : 28 : NumDays[Month - 1]);
	}
	short clsDate::GetTheNumberOfDaysInMonth()
	{
		return clsDate::GetTheNumberOfDaysInMonth(*this);
	}

	 short clsDate::GetTheNumberOfHoursInAMonth(short Month, short Year)
	{

		 //if (!_ValidateDateOrWarn(0,Month,Year))return-1;
		return clsDate::GetTheNumberOfDaysInMonth(Month, Year) * 24;
	}
	 short clsDate::GetTheNumberOfHoursInAMonth(clsDate Date)
	{
		 ///if (!_ValidateDateOrWarn(Date))	 return-1;
		return clsDate::GetTheNumberOfDaysInMonth(Date._Month, Date._Year) * 24;
	}
	short clsDate::GetTheNumberOfHoursInAMonth()
	{
		return clsDate::GetTheNumberOfHoursInAMonth(this->_Month, this->_Year);
	}

    short clsDate::GetTheNumberOfMinutesInAMonth(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return clsDate::GetTheNumberOfHoursInAMonth(Date._Month, Date._Year) * 60;
	}
	short clsDate::GetTheNumberOfMinutesInAMonth(short Month, short Year)
	{
		//if (!_ValidateDateOrWarn(0,Month,Year))	 return-1;
		return clsDate::GetTheNumberOfHoursInAMonth(Month, Year) * 60;
	}
	short clsDate::GetTheNumberOfMinutesInAMonth()
	{
		return clsDate::GetTheNumberOfMinutesInAMonth(this->_Month, this->_Year);
	}

	short clsDate::GetTheNumberOfSecondsInAMonth(short Month, short Year)
	{
		//if (!_ValidateDateOrWarn(0,Month,Year))	 return-1;

		return clsDate::GetTheNumberOfMinutesInAMonth(Month, Year) * 60;
	}
	short clsDate::GetTheNumberOfSecondsInAMonth(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return clsDate::GetTheNumberOfMinutesInAMonth(Date._Month, Date._Year) * 60;
	}
	short clsDate::GetTheNumberOfSecondsInAMonth()
	{
		return clsDate::GetTheNumberOfSecondsInAMonth(this->_Month, this->_Year);
	}

	short clsDate::GetTheNumberOfHoursInADay()
	{
		return 24;
	}

	short clsDate::GetTheNumberOfMinutesInADay()
	{
		return clsDate::GetTheNumberOfHoursInADay() * 60;
	}

	short clsDate::GetTheNumberOfSecondsInADay()
	{
		return clsDate::GetTheNumberOfMinutesInADay() * 60;
	}

	short clsDate::GetDayOrderInAWeek(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		short a = 0, y = 0, m = 0, d = 0;

		a = (14 - Date._Month) / 12;
		y = Date._Year - a;
		m = Date._Month + 12 * a - 2;

		d = (Date._Day + y + (y / 4) - (y / 100) + (y / 400) + (31 * m / 12)) % 7;
		return d;
	}
	short clsDate::GetDayOrderInAWeek()
	{
		return clsDate::GetDayOrderInAWeek(*this);
	}

	 string clsDate::GetDayName(clsDate Date)
	{
		// if (!_ValidateDateOrWarn(Date))	 return"";

		string DaysNames[] = { "Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday" };

		return DaysNames[clsDate::GetDayOrderInAWeek(Date)];
	}
	string clsDate::GetDayName()
	{
		return clsDate::GetDayName(*this);
	}

	 string clsDate::GetMonthName(clsDate Date)
	{
		 //if (!_ValidateDateOrWarn(Date))	 return"";

		string MonthsNames[] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };
		return MonthsNames[Date._Month - 1];
	}

	 void clsDate::PrintMonthCalendar(clsDate Date)
	{
//		 if (!_ValidateDateOrWarn(Date))	 return;

		short TotalDays = clsDate::GetTheNumberOfDaysInMonth(Date._Month, Date._Year);
		short FirstDayOrderInWeek = clsDate::GetDayOrderInAWeek(Date);
		string MonthName = clsDate::GetMonthName(Date);
		printf("\n  ________________%s_______________\n", MonthName.c_str());
		printf("\n  Sun  Mon  Tue  Wed  Thu  Fri  Sat  \n");
		short i = 0;
		for (i = 0; i < FirstDayOrderInWeek; i++)
		{
			cout << "     ";
		}

		for (short j = 1; j < TotalDays; j++)
		{
			printf("%5d", j);

			if (++i == 7)
			{
				printf("\n");
				i = 0;
			}
		}
		printf("\n  _________________________________\n");


	}
	void clsDate::PrintMonthCalendar()
	{
		clsDate::PrintMonthCalendar(*this);
	}

	void clsDate::PrintYearCalander(clsDate Date)
	{
	//	if (!_ValidateDateOrWarn(Date))	 return;

		printf("\n  __________________________________\n");
		printf("\n           Year - %d\n", Date._Year);
		printf("\n  __________________________________\n");

		for (short i = 1; i <= 12; i++)
		{
			Date._Month = i;
			clsDate::PrintMonthCalendar(Date);
			printf("\n\n");
		}

	}
	void clsDate::PrintYearCalander()
	{
		clsDate::PrintYearCalander(*this);
	}

	 short clsDate::GetTheNumberOfDaysFromTheBeginningOfTheYear(clsDate Date)
	{
		// if (!_ValidateDateOrWarn(Date))	 return-1;

		short TotalDays = 0;
		short Month = Date._Month;
		for (short i = 1; i < Month; i++)
		{
			Date._Month = i;
			TotalDays += clsDate::GetTheNumberOfDaysInMonth(Date);
		}
		TotalDays += Date._Day;

		return TotalDays;
	}
	short clsDate::GetTheNumberOfDaysFromTheBeginningOfTheYear()
	{
		return clsDate::GetTheNumberOfDaysFromTheBeginningOfTheYear(*this);
	}


	clsDate clsDate::GetDateFromDayOrderInYear(short DayOrderInyear, short Year)
	{
		//if (!_ValidYearOrWarn(Year))	 return-1;

		clsDate Date;
		Date._Year = Year;
		Date._Month = 1;

		short Remainingdays = DayOrderInyear;
		short DaysInMonth = 0;
		while (true)
		{
			DaysInMonth = clsDate::GetTheNumberOfDaysInMonth(Date);
			if (Remainingdays > DaysInMonth)
			{
				Date._Month++;
				Remainingdays -= DaysInMonth;
			}
			else
			{
				Date._Day = Remainingdays;
				break;
			}
		}

		return Date;
	}
	clsDate clsDate::GetDateFromDayOrderInYear()
	{
		return  clsDate::GetDateFromDayOrderInYear(this->_Day, this->_Year);
	}

	bool clsDate::IsLastDayInMonth(clsDate Date)
	{
//		if (!_ValidateDateOrWarn(Date))	 return-1;

		return (Date._Day == clsDate::GetTheNumberOfDaysInMonth(Date));
	}
	bool clsDate::IsLastDayInMonth()
	{
		return clsDate::IsLastDayInMonth(*this);
	}

	bool clsDate::IsLastMonthInYear(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return(Date._Month == 12);
	}
	bool clsDate::IsLastMonthInYear()
	{
		return clsDate::IsLastMonthInYear(*this);
	}

	clsDate clsDate::AddDaysToDate(clsDate& Date, short NumbersOfDaysToAdd)
	{
//if (!_ValidateDateOrWarn(Date))	 return-1;

		short TotalDaysToAdd = NumbersOfDaysToAdd + Date._Day;
		short NumberOfDaysInMonth = 0;
		Date._Day = 1;
		while (true)
		{
			NumberOfDaysInMonth = clsDate::GetTheNumberOfDaysInMonth(Date);
			if (TotalDaysToAdd > NumberOfDaysInMonth)
			{
				if (clsDate::IsLastMonthInYear(Date))
				{
					Date._Month = 1;
					Date._Year++;
				}
				else
				{
					Date._Month++;
				}
				TotalDaysToAdd -= NumberOfDaysInMonth;
			}
			else
			{
				Date._Day = TotalDaysToAdd;
				return Date;
			}
		}
	}
	clsDate clsDate::AddDaysToDate(short NumberOfDaysToAdd)
	{
		if (NumberOfDaysToAdd < 0)
		{
		cout << "\nNumber Of Days TO Add Is Negative :(";		
		}
		return clsDate::AddDaysToDate(*this, NumberOfDaysToAdd);
	}

	 clsDate clsDate::AddDaysToDate2(clsDate& Date, short NumbersOfDaysToAdd)
	{
		// if (!_ValidateDateOrWarn(Date))	 return-1;

		short TotalDaysToAdd = NumbersOfDaysToAdd + clsDate::GetTheNumberOfDaysFromTheBeginningOfTheYear(Date);
		short NumberOfDaysInYear = 0;
		short NumberOfDaysInMonth = 0;
		short RemainingDays = TotalDaysToAdd;
		Date._Month = 1;

		while (true)
		{
			NumberOfDaysInYear = clsDate::GetTheNumberOfDaysInAYear(Date._Year);
			NumberOfDaysInMonth = clsDate::GetTheNumberOfDaysInMonth(Date);
			if (RemainingDays > NumberOfDaysInYear)
			{
				RemainingDays -= NumberOfDaysInYear;
				Date._Year++;
			}
			else
			{
				if (RemainingDays > NumberOfDaysInMonth)
				{
					Date._Month++;
					RemainingDays -= NumberOfDaysInMonth;
					if (clsDate::IsLastMonthInYear(Date))
					{
						Date._Month = 1;
						Date._Year++;
					}
				}
				else
				{
					Date._Day = RemainingDays;
					return Date;
				}
			}
		}
	}
	clsDate clsDate::AddDaysToDate2(short NumberOfDaysToAdd)
	{
		return clsDate::AddDaysToDate2(*this, NumberOfDaysToAdd);;
	}

	 bool clsDate::IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
	{
		 if (!Date1.IsValid())
		 {
			 cout << "\nDate Is 1  Invalid Change it First :)";
			 return-1;
		 }
		 if (!Date2.IsValid())
		 {
			 cout << "\nDate2 Is Invalid Change it First :)";
			 return-1;
		 }
		return(Date1._Year < Date2._Year ? true : (Date1._Year == Date2._Year ? (Date1._Month < Date2._Month ? true : (Date1._Month == Date2._Month ? (Date1._Day < Date2._Day) : false)) : false));
	}
	bool clsDate::IsDate1BeforeDate2(clsDate Date2)
	{
		if (!Date2.IsValid())
		{
			cout << "\nDate2 Is Invalid Change it First :)";
			return-1;
		}
		return clsDate::IsDate1BeforeDate2(*this, Date2);
	}

	 bool clsDate::IsDate1EqualsToDate2(clsDate Date1, clsDate Date2)
	{
		 if (!Date1.IsValid())
		 {
			 cout << "\nDate1 Is Invalid Change it First :)";
			 return-1;
		 }
		 if (!Date2.IsValid())
		 {
			 cout << "\nDate2 Is Invalid Change it First :)";
			 return-1;
		 }
		return (Date1._Day == Date2._Day ? (Date1._Month == Date2._Month ? (Date1._Year == Date2._Year) : false) : false);
	}
	bool clsDate::IsDate1EqualsToDate2(clsDate Date2)
	{
		if (!Date2.IsValid())
		{
			cout << "\nDate2 Is Invalid Change it First :)";
			return-1;
		}
		return clsDate::IsDate1EqualsToDate2(*this, Date2);
	}

	 clsDate clsDate::IncreaseDateByOnDay(clsDate& Date)
	{
		 //if (!_ValidateDateOrWarn(Date))	 return-1;

		if (clsDate::IsLastDayInMonth(Date))
		{
			Date._Day = 1;
			if (clsDate::IsLastMonthInYear(Date))
			{
				Date._Month = 1;
				Date._Year++;
			}
			else
			{
				Date._Month++;
			}
		}
		else
		{
			Date._Day++;
		}
		return Date;
	}
	clsDate clsDate::IncreaseDateByOnDay()
	{
		return clsDate::IncreaseDateByOnDay(*this);
	}

	 void clsDate::SwapDates(clsDate& Date1, clsDate& Date2)
	{
		 if (!Date1.IsValid())
		 {
			 cout << "\nDate1 Is Invalid Change it First :)";
			 return;
		 }
		 if (!Date2.IsValid())
		 {
			 cout << "\nDate2 Is Invalid Change it First :)";
			 return;
		 }
		clsDate TempDate;
		TempDate = Date1;
		Date1 = Date2;
		Date2 = TempDate;
	}

	 short clsDate::GetDiffrenceInDays(clsDate Date1, clsDate Date2, short IncludeLastDay)
	{

		 if (!Date1.IsValid())
		 {
			 cout << "\nDate1 Is Invalid Change it First :)";
			 return-1;
		 }
		 
		 if (!Date2.IsValid())
		 {
			 cout << "\nDate2 Is Invalid Change it First :)";
			 return-1;
		 }
		if (clsDate::IsDate1EqualsToDate2(Date1, Date2))
		{
			return (IncludeLastDay ? 1 : 0);
		}

		short DiffrenceCounter = 0;
		short ReverseFlag = 1;

		if (!clsDate::IsDate1BeforeDate2(Date1, Date2))
		{
			clsDate::SwapDates(Date1, Date2);
			ReverseFlag = -1;
		}


		while (clsDate::IsDate1BeforeDate2(Date1, Date2))
		{
			DiffrenceCounter++;
			Date1 = clsDate::IncreaseDateByOnDay(Date1);
		}

		return ((IncludeLastDay ? ++DiffrenceCounter : DiffrenceCounter) * ReverseFlag);

	}
	short clsDate::GetDiffrenceInDays(clsDate Date2, short IncludeLastDay)
	{
		if (!Date2.IsValid())
		{
			cout << "\nDate2 Is Invalid Change it First :)";
			return-1;
		}
		return clsDate::GetDiffrenceInDays(*this, Date2, IncludeLastDay);
	}

	//   AGE

	short clsDate::GetMyAgeInYears(clsDate Birthday)
	{
		if (!Birthday.IsValid())
		{
			cout << "\nBirthday Is Invalid Change it First :)";
			return-1;
		}
		return (clsDate::GetSystemDate()._Year - Birthday._Year);
	}
	short clsDate::GetMyAgeInYears()
	{
		return clsDate::GetMyAgeInYears(this);
	}


	short clsDate::GetMyAgeInDays(clsDate BirthDay)
	{
		if (!BirthDay.IsValid())
		{
			cout << "\nBirthDay Is Invalid Change it First :)";
			return-1;
		}
		clsDate ToDay;
		return clsDate::GetDiffrenceInDays(BirthDay, ToDay);
	}
	short clsDate::GetMyAgeInDays()
	{
		return  clsDate::GetMyAgeInDays(*this);
	}

	float clsDate::GetMyAgeInWeeks(clsDate BirthDay)
	{
		if (!BirthDay.IsValid())
		{
			cout << "\nBirthDay Is Invalid Change it First :)";
			return-1;
		}
		float Weeks = 0;
		clsDate ToDay = clsDate::GetSystemDate();
		for (short i = BirthDay._Year; i < ToDay._Year; i++)
		{
			Weeks += clsDate::GetTheNumberOfWeeksInYear(i);
		}
		Weeks += (float)(clsDate::GetTheNumberOfDaysFromTheBeginningOfTheYear(ToDay) / 7);
		return Weeks;
	}
	float clsDate::GetMyAgeInWeeks()
	{
		return clsDate::GetMyAgeInWeeks(this);
	}

	short  clsDate::GetMyAgeInMonths(clsDate BirthDay)
	{
		if (!BirthDay.IsValid())
		{
			cout << "\nBirthDay Is Invalid Change it First :)";
			return-1;
		}
		clsDate ToDay = clsDate::GetSystemDate();
		short Months = 0;

		if (ToDay._Month < BirthDay._Month)
		{
			if (ToDay._Day < BirthDay._Day)
			{
				Months = ((clsDate::GetMyAgeInYears(BirthDay) - 1) * 12 + (12 + ToDay._Month - BirthDay._Month) - 1);
			}
			else
			{
				Months = ((clsDate::GetMyAgeInYears(BirthDay) - 1) * 12 + (12 + ToDay._Month - BirthDay._Month));

			}

		}

		else if (ToDay._Month == BirthDay._Month)
		{
			if (ToDay._Day < BirthDay._Day)
			{
				Months = ((clsDate::GetMyAgeInYears(BirthDay) * 12) - 1);
			}
			else
			{
				Months = (clsDate::GetMyAgeInYears(BirthDay) * 12);
			}
		}
		else if (ToDay._Month > BirthDay._Month)
		{
			if (ToDay._Day < BirthDay._Day)
			{
				Months = ((clsDate::GetMyAgeInYears(BirthDay) * 12) + (ToDay._Month - BirthDay._Month - 1));
			}
			else
			{
				Months = ((clsDate::GetMyAgeInYears(BirthDay) * 12) + (ToDay._Month - BirthDay._Month));
			}
		}

		return Months;

	}
	short clsDate::GetMyAgeInMonths()
	{
		return  clsDate::GetMyAgeInMonths(this);
	}


	//      I N C R E A S E      D A T E

	clsDate clsDate::IncreaseDateByXDays(clsDate& Date, short xDays)
	{
	//	if (!_ValidateDateOrWarn(Date))	 return-1;

		for (short i = 0; i < xDays; i++)
		{
			Date = clsDate::IncreaseDateByOnDay(Date);
		}
		return Date;
	}
	clsDate clsDate::IncreaseDateByXDays(short XDays)
	{
		return clsDate::IncreaseDateByXDays(*this, XDays);
	}

	clsDate clsDate::IncreaseDateByOneWeek(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return clsDate::IncreaseDateByXDays(Date, 7);
	}
	clsDate clsDate::IncreaseDateOneByWeek()
	{
		return clsDate::IncreaseDateByOneWeek(*this);
	}

	clsDate clsDate::IncreaseDateByXWeeks(clsDate& Date, short XWeeks)
	{
	///	if (!_ValidateDateOrWarn(Date))	 return-1;

		for (short i = 0; i < XWeeks; i++)
		{
			Date = clsDate::IncreaseDateByOneWeek(Date);
		}
		return Date;
	}
	clsDate clsDate::IncreaseDateByXWeeks(short XWeeks)
	{
		return  clsDate::IncreaseDateByXWeeks(*this, XWeeks);
	}

	clsDate clsDate::IncreaseDateByOneMonth(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		clsDate::IsLastMonthInYear(Date) ? Date._Month = 1 : Date._Month++;
		short NumberOfDaysInCurrentMonth = 0;
		NumberOfDaysInCurrentMonth = clsDate::GetTheNumberOfDaysInMonth(Date);
		if (Date._Day > NumberOfDaysInCurrentMonth)
			Date._Day = NumberOfDaysInCurrentMonth;
		return Date;
	}
	clsDate clsDate::IncreaseDateByOneMonth()
	{
		return clsDate::IncreaseDateByOneMonth(*this);
	}

	 clsDate clsDate::IncreaseDateByXMonths(clsDate& Date, short XMonths)
	{
		 //if (!_ValidateDateOrWarn(Date))	 return-1;

		for (short i = 0; i < XMonths; i++)
		{
			Date = clsDate::IncreaseDateByOneMonth(Date);
		}
		return Date;
	}
	clsDate clsDate::IncreaseDateByXMonths(short XMonths)
	{

		return clsDate::IncreaseDateByXMonths(*this, XMonths);
	}

	 clsDate clsDate::IncreaseDateByOneYear(clsDate& Date)
	{
		// if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year++;
		return Date;
	}
	clsDate clsDate::IncreaseDateByOneYear()
	{
		return clsDate::IncreaseDateByOneYear(*this);
	}

	clsDate clsDate::IncreaseDateByXYears(clsDate& Date, short XYears)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year += XYears;
		return Date;
	}
	clsDate clsDate::IncreaseDateByXYears(short XYears)
	{
		return clsDate::IncreaseDateByXYears(*this, XYears);
	}

	clsDate clsDate::IncreaseDateByOneDecade(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year += 10;
		return Date;
	}
	clsDate clsDate::IncreaseDateByOneDecade()
	{
		return clsDate::IncreaseDateByOneDecade(*this);
	}

	clsDate clsDate::IncreaseDateByXDecades(clsDate& Date, short XDecades)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year += (XDecades * 10);
		return Date;
	}
	clsDate clsDate::IncreaseDateByXDecades(short XDecades)
	{
		return clsDate::IncreaseDateByXDecades(*this, XDecades);
	}

	clsDate clsDate::IncreaseDateByOneCentry(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year += 100;
		return Date;
	}
	clsDate clsDate::IncreaseDateByOneCentry()
	{
		return clsDate::IncreaseDateByOneCentry(*this);
	}

	clsDate clsDate::IncreaseDateByXCentries(clsDate& Date, short XCentries)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year += (XCentries * 100);
		return Date;
	}
	clsDate clsDate::IncreaseDateByXCentries(short XCentries)
	{
		return clsDate::IncreaseDateByXCentries(*this, XCentries);
	}

	clsDate clsDate::IncreaseDateByMillennuim(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year += 1000;
		return Date;
	}
	clsDate clsDate::IncreaseDateByMillennuim()
	{
		return clsDate::IncreaseDateByMillennuim(*this);
	}

	//     D E C R E A S E    D A T E

	bool clsDate::IsFirstDayInMonth(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return (Date._Day == 1);
	}
	bool clsDate::IsFirstDayInMonth()
	{
		return clsDate::IsFirstDayInMonth(*this);
	}

	bool clsDate::IsFirstMonthInYear(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return (Date._Month == 1);
	}


	clsDate clsDate::DecreaseDateByOneDay(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		if (clsDate::IsFirstDayInMonth(Date))
		{
			if (clsDate::IsFirstMonthInYear(Date))
			{
				Date._Month = 1;
				Date._Year--;
			}
			else
			{
				Date._Month--;
			}
			Date._Day = clsDate::GetTheNumberOfDaysInMonth(Date);
		}
		else
		{
			Date._Day--;
		}
		return Date;
	}
	clsDate clsDate::DecreaseDateByOneDay()
	{
		return clsDate::DecreaseDateByOneDay(*this);
	}

	clsDate clsDate::DecreaseDateByXDays(clsDate& Date, short XDays)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		for (short i = 0; i < XDays; i++)
		{
			Date = clsDate::DecreaseDateByOneDay(Date);
		}
		return Date;
	}
	clsDate clsDate::DecreaseDateByXDays(short XDays)
	{
		return clsDate::DecreaseDateByXDays(*this, XDays);
	}

	clsDate clsDate::DecreaseDateByOneWeek(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		for (short i = 0; i < 7; i++)
			Date = clsDate::DecreaseDateByOneDay(Date);
		return Date;
	}
	clsDate clsDate::DecreaseDateByOneWeek()
	{
		return clsDate::DecreaseDateByOneWeek(*this);
	}

	clsDate clsDate::DecreaseDateByXWeeks(clsDate& Date, short XWeeks)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		for (short i = 0; i < XWeeks; i++)
		{
			Date = clsDate::DecreaseDateByOneWeek(Date);
		}
		return Date;
	}
	clsDate clsDate::DecreaseDateByXWeeks(short XWeeks)
	{
		return clsDate::DecreaseDateByXWeeks(*this, XWeeks);
	}

	clsDate clsDate::DecreaseDateByOneMonth(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		clsDate::IsFirstMonthInYear(Date) ? Date._Month = 1 : Date._Month--;
		return Date;
	}
	clsDate clsDate::DecreaseDateByOneMonth()
	{
		return clsDate::DecreaseDateByOneMonth(*this);
	}

	clsDate clsDate::DecreaseDateByXMonths(clsDate& Date, short XMonths)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		for (short i = 0; i < XMonths; i++)
		{
			Date = clsDate::DecreaseDateByOneMonth(Date);
		}
		return Date;
	}
	clsDate clsDate::DecreaseDateByXMonths(short XMonths)
	{
		return clsDate::DecreaseDateByXMonths(*this, XMonths);
	}

	clsDate clsDate::DecreaseDateByOneYear(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year--;
		return Date;
	}
	clsDate clsDate::DecreaseDateByOneYear()
	{
		return clsDate::DecreaseDateByOneYear(*this);
	}

	clsDate clsDate::DecreaseDateByXYears(clsDate& Date, short XYears)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year -= XYears;
		return Date;
	}
	clsDate clsDate::DecreaseDateByXYears(short XYears)
	{
		return clsDate::DecreaseDateByXYears(*this, XYears);
	}

	clsDate clsDate::DecreaseDateByOneDecade(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year -= 10;
		return Date;
	}
	clsDate clsDate::DecreaseDateByOneDecade()
	{
		return clsDate::DecreaseDateByOneDecade(*this);
	}

	clsDate clsDate::DecreaseDateByXDecades(clsDate& Date, short XDecades)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year -= (XDecades * 10);
		return Date;
	}
	clsDate clsDate::DecreaseDateByXDecades(short XDecades)
	{
		return clsDate::DecreaseDateByXDecades(*this, XDecades);
	}

	clsDate clsDate::DecreaseDateByOneCentry(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year -= 100;
		return Date;
	}
	clsDate clsDate::DecreaseDateByOneCentry()
	{
		return clsDate::DecreaseDateByOneCentry(*this);
	}

	clsDate clsDate::DecreaseDateByXCentries(clsDate& Date, short XCentries)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year -= (XCentries * 100);
		return Date;
	}
	clsDate clsDate::DecreaseDateByXCentries(short XCentries)
	{
		return clsDate::DecreaseDateByXCentries(*this, XCentries);
	}

	clsDate clsDate::DecreaseDateByOneMillennium(clsDate& Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		Date._Year -= 1000;
		return Date;
	}
	clsDate clsDate::DecreaseDateByOneMillennium()
	{
		return  clsDate::DecreaseDateByOneMillennium(*this);
	}

	bool clsDate::IsEndOfWeek(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;
	
		return (clsDate::GetDayOrderInAWeek(Date) == 6);
	}
	bool clsDate::IsEndOfWeek()
	{
		return clsDate::IsEndOfWeek(*this);
	}

	bool clsDate::IsWeekEnd(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		short DayOrder = clsDate::GetDayOrderInAWeek(Date);
		return (DayOrder == 6 || DayOrder == 5);
	}
	bool clsDate::IsWeekEnd()
	{
		return clsDate::IsWeekEnd(*this);
	}

	bool clsDate::IsBusinessDay(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return !(clsDate::IsWeekEnd(Date));
	}
	bool clsDate::IsBusinessDay()
	{
		return clsDate::IsBusinessDay(*this);
	}

	short clsDate::DaysUntilEndOfWeek(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return (6 - clsDate::GetDayOrderInAWeek(Date));
	}
	short clsDate::DaysUntilEndOfWeek()
	{
		return clsDate::DaysUntilEndOfWeek(*this);
	}

	short clsDate::DaysUntilEndOfMonths(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return (clsDate::GetTheNumberOfDaysInMonth(Date) - Date._Day);
	}
	short clsDate::DaysUntilEndOfMonths()
	{
		return clsDate::DaysUntilEndOfMonths(*this);
	}

	short clsDate::DaysUntilEndOfYear(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return-1;

		return (clsDate::GetTheNumberOfDaysInAYear(Date._Year) - clsDate::GetTheNumberOfDaysFromTheBeginningOfTheYear(Date));
	}
	short clsDate::DaysUntilEndOfYear()
	{
		return clsDate::DaysUntilEndOfYear(*this);
	}

	short clsDate::CalculateVacationDays(clsDate _DateFrom, clsDate _DateTo, bool IncludeLastDay)
	{
		if (!_DateFrom.IsValid())
		{
			cout << "\nDate From Is Invalid Change it First :)";
			return-1;
		}
		if (!_DateTo.IsValid())
		{
			cout << "\nDate To Is Invalid Change it First :)";
			return-1;
		}
		if (clsDate::IsDate1EqualsToDate2(_DateFrom, _DateTo))
			return 0;

		short SwapDateFalg = 1;

		if (!clsDate::IsDate1BeforeDate2(_DateFrom, _DateTo))
		{
			clsDate::SwapDates(_DateFrom, _DateTo);
			SwapDateFalg = -1;
		}

		short TotalVacationDays = 0;

		if (clsDate::IsDate1BeforeDate2(_DateFrom, _DateTo))
		{
			if (!clsDate::IsWeekEnd(_DateFrom))
			{
				TotalVacationDays++;
			}
			_DateFrom = clsDate::IncreaseDateByOnDay(_DateFrom);
		}
		return ((IncludeLastDay ? TotalVacationDays++ : TotalVacationDays) * SwapDateFalg);
	}
	short clsDate::CalculateVacationDays(clsDate _DateTo, short IncludeLastDay)
	{
		if (!_DateTo.IsValid())
		{
			cout << "\nDate To Is Invalid Change it First :)";
			return-1;
		}
		return clsDate::CalculateVacationDays(*this, _DateTo, IncludeLastDay);
	}

	clsDate clsDate::CalculateVacationReturnDate(clsDate _DateFrom, short VacationDays)
	{
		if (!_DateFrom.IsValid())
		{
			cout << "\nDate From Is Invalid Change it First :)";
			return-1;
		}
		if (VacationDays == 0)
		{
			return _DateFrom;
		}

		clsDate ReturnDate = _DateFrom;
		short NumberOfWeekEndDays = 0;
		for (short i = 0; i < VacationDays + NumberOfWeekEndDays; i++)
		{
			if (clsDate::IsWeekEnd(ReturnDate))
				NumberOfWeekEndDays++;

			ReturnDate = clsDate::IncreaseDateByOnDay(ReturnDate);

		}
		while (clsDate::IsWeekEnd(ReturnDate))
			ReturnDate = clsDate::IncreaseDateByOnDay(ReturnDate);
		return ReturnDate;
	}
	clsDate clsDate::CalculateVacationReturnDate(short VacationDays)
	{
		return clsDate::CalculateVacationReturnDate(*this, VacationDays);
	}

	 bool clsDate::IsDate1AfterDate2(clsDate Date1, clsDate Date2)
	{
		 if (!Date1.IsValid())
		 {
			 cout << "\nDate1 Is Invalid Change it First :)";
			 return-1;
		 }

		 if (!Date2.IsValid())
		 {
			 cout << "\nDate2 Is Invalid Change it First :)";
			 return-1;
		 }

		return (Date1._Year > Date2._Year ? true : (Date1._Year == Date2._Year ? (Date1._Month > Date2._Month ? true : (Date1._Month == Date2._Month ? (Date1._Day > Date2._Day) : false)) : false));
	}
	bool clsDate::IsDate1AfterDate2(clsDate Date2)
	{
		if (!Date2.IsValid())
		{
			cout << "\nDate2 Is Invalid Change it First :)";
			return-1;
		}
		return clsDate::IsDate1AfterDate2(*this, Date2);
	}


	clsDate::enDateStatus clsDate::CompareDate(clsDate Date1, clsDate Date2)
	{
		if (IsDate1BeforeDate2(Date1, Date2))
			return enDateStatus::eBefore;
		if (IsDate1EqualsToDate2(Date1, Date2))
			return enDateStatus::eEqual;
		if (IsDate1AfterDate2(Date1, Date2))
			return enDateStatus::eAfter;

	}
	clsDate::enDateStatus clsDate::CompareDate(clsDate Date2)
	{
		return  clsDate::CompareDate(Date2);
	}

	 string clsDate::GetStringDate(clsDate Date,bool FullDate)
	{
		
		 string SDate = "";
		 SDate= to_string(Date._Day) + "/" + to_string(Date._Month) + "/" + to_string(Date._Year);
		 if (!FullDate)
			 return SDate;
		 SDate += " - " + to_string(Date._Hour)+":" + to_string(Date._Minute)+":" + to_string(Date._Second);
		return SDate;
	}
	string clsDate::GetStringDate()
	{

		return clsDate::GetStringDate(*this);
	}
	void clsDate::Print(clsDate Date)
	{
		//if (!_ValidateDateOrWarn(Date))	 return;

		cout << clsDate::GetStringDate(Date);
	}
	void clsDate::Print()
	{
		clsDate::Print(*this);
	}

//Operator Overloading

	bool clsDate::operator<(const clsDate& Date2)const
	{
		//if (!_ValidateDateOrWarn(Date2))	 return-1;

		return clsDate::IsDate1BeforeDate2(this, Date2);
	}
	bool clsDate::operator>(const clsDate& Date2)const
	{
		//if (!_ValidateDateOrWarn(Date2))	 return-1;

		return clsDate::IsDate1AfterDate2(this, Date2);
	}
	bool clsDate::operator==(const clsDate& Date2)const
	{
		//if (!_ValidateDateOrWarn(Date2))	 return-1;

		return clsDate::IsDate1EqualsToDate2(this, Date2);
	}
	
