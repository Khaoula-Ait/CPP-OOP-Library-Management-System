#pragma once
#pragma warning (disable :4996)
#include<iostream>
#include<ctime>
#include<vector>
#include<iomanip>
#include"clsString.h"


using namespace std;

class clsDate
{/*
	static bool _ValidateDateOrWarn(clsDate Date);
	static bool _ValidateDateOrWarn(short Day,short Month,short Year);
	static bool _ValidYearOrWarn(short Year);*/


private:
	short _Second = 0;
	short _Minute = 0;
	short _Hour = 0;
	short _Day = 0;
	short _Month = 0;
	short _Year = 0;

	bool _MarkInvaidDate = false;

public:

	clsDate(bool FullDate = false);

	clsDate(string SDate, bool FullDate = false);

	clsDate(short Day, short Month, short Year);
	clsDate(short Second, short Minute, short Hour, short Day, short Month, short Year);

	clsDate(short NumberOfDaysFromTheBegginningOfTheYear, short Year);

	static clsDate GetSystemDate(short FullDate = false);


	short Second();
	void Second(short Second);

	short Minute();
	void Minute(short Minute);

	short Hour();
	void Hour(short Hour);

	short Day();
	void Day(short Day);

	short Month();
	void Month(short Month);

	short Year();
	void Year(short Year);



	static bool IsALeapYear(short Year);
	static bool IsLeapYear(clsDate Date);
	bool IsaLeapYear();

	static bool IsValid(clsDate Date);
	bool IsValid();
	static bool IsValid(short Second, short Minute, short Hour, short Day, short Month, short Year);
	static bool IsValid(short Day, short Month, short Year);

	static float GetTheNumberOfWeeksInYear(short Year);
	static float GetTheNumberOfWeeksInYear(clsDate Date);
	float GetTheNumberOfWeeksInYear();

	

	static short GetTheNumberOfDaysInAYear(short Year);
	static short GetTheNumberOfDaysInAYear(clsDate Date);
	short GetTheNumberOfDaysInAYear();

	static short GetTheNumberOfHoursInAYear(short Year);
	static short GetTheNumberOfHoursInAYear(clsDate Date);
	short GetTheNumberOfHoursInAYear();

	static short GetTheNumberOfMinutesInAYear(short Year);
	static short GetTheNumberOfMinutesInAYear(clsDate Date);
	short GetTheNumberOfMinutesInAYear();


	static short GetTheNumberOfSecondsInAYear(short Year);
	static short GetTheNumberOfSecondsInAYear(clsDate Date);
	short GetTheNumberOfSecondsInAYear();

	static short GetTheNumberOfDaysInMonth(clsDate Date);
	static short GetTheNumberOfDaysInMonth(short Month, short Year);
	short GetTheNumberOfDaysInMonth();

	static short GetTheNumberOfHoursInAMonth(short Month, short Year);
	static short GetTheNumberOfHoursInAMonth(clsDate Date);
	short GetTheNumberOfHoursInAMonth();

	static short GetTheNumberOfMinutesInAMonth(clsDate Date);
	static short GetTheNumberOfMinutesInAMonth(short Month, short Year);
	short GetTheNumberOfMinutesInAMonth();

	static short GetTheNumberOfSecondsInAMonth(short Month, short Year);
	static short GetTheNumberOfSecondsInAMonth(clsDate Date);
	short GetTheNumberOfSecondsInAMonth();

	static short GetTheNumberOfHoursInADay();

	static short GetTheNumberOfMinutesInADay();

	static short GetTheNumberOfSecondsInADay();

	static short GetDayOrderInAWeek(clsDate Date);
	short GetDayOrderInAWeek();

	static string GetDayName(clsDate Date);
	string GetDayName();

	static string GetMonthName(clsDate Date);

	static void PrintMonthCalendar(clsDate Date);
	void PrintMonthCalendar();

	static void PrintYearCalander(clsDate Date);
	void PrintYearCalander();

	static short GetTheNumberOfDaysFromTheBeginningOfTheYear(clsDate Date);
	short GetTheNumberOfDaysFromTheBeginningOfTheYear();


	static clsDate GetDateFromDayOrderInYear(short DayOrderInyear, short Year);
	clsDate GetDateFromDayOrderInYear();

	static bool IsLastDayInMonth(clsDate Date);
	bool IsLastDayInMonth();

	static bool IsLastMonthInYear(clsDate Date);
	bool IsLastMonthInYear();

	static clsDate AddDaysToDate(clsDate& Date, short NumbersOfDaysToAdd);
	clsDate AddDaysToDate(short NumberOfDaysToAdd);

	static clsDate AddDaysToDate2(clsDate& Date, short NumbersOfDaysToAdd);
	clsDate AddDaysToDate2(short NumberOfDaysToAdd);

	static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2);
	bool IsDate1BeforeDate2(clsDate Date2);

	static bool IsDate1EqualsToDate2(clsDate Date1, clsDate Date2);
	bool IsDate1EqualsToDate2(clsDate Date2);

	static clsDate IncreaseDateByOnDay(clsDate& Date);
	clsDate IncreaseDateByOnDay();

	static void SwapDates(clsDate& Date1, clsDate& Date2);

	static short GetDiffrenceInDays(clsDate Date1, clsDate Date2, short IncludeLastDay = true);
	short GetDiffrenceInDays(clsDate Date2, short IncludeLastDay = true);

	//   AGE

	static short GetMyAgeInYears(clsDate Birthday);
	short GetMyAgeInYears();


	static short GetMyAgeInDays(clsDate BirthDay);
	short GetMyAgeInDays();

	static float GetMyAgeInWeeks(clsDate BirthDay);
	float GetMyAgeInWeeks();
	
	 static short  GetMyAgeInMonths(clsDate BirthDay);
	 short GetMyAgeInMonths();


		//      I N C R E A S E      D A T E

	static clsDate IncreaseDateByXDays(clsDate& Date, short xDays);
	clsDate IncreaseDateByXDays(short XDays);

	static clsDate IncreaseDateByOneWeek(clsDate& Date);
	clsDate IncreaseDateOneByWeek();

	static clsDate IncreaseDateByXWeeks(clsDate& Date, short XWeeks);
	clsDate IncreaseDateByXWeeks(short XWeeks);

	static clsDate IncreaseDateByOneMonth(clsDate& Date);
	clsDate IncreaseDateByOneMonth();

	static clsDate IncreaseDateByXMonths(clsDate& Date, short XMonths);
	clsDate IncreaseDateByXMonths(short XMonths);

	static clsDate IncreaseDateByOneYear(clsDate& Date);
	clsDate IncreaseDateByOneYear();

	static clsDate IncreaseDateByXYears(clsDate& Date, short XYears);
	clsDate IncreaseDateByXYears(short XYears);

	static clsDate IncreaseDateByOneDecade(clsDate& Date);
	clsDate IncreaseDateByOneDecade();

	static clsDate IncreaseDateByXDecades(clsDate& Date, short XDecades);
	clsDate IncreaseDateByXDecades(short XDecades);

	static clsDate IncreaseDateByOneCentry(clsDate& Date);
	clsDate IncreaseDateByOneCentry();

	static clsDate IncreaseDateByXCentries(clsDate& Date, short XCentries);
	clsDate IncreaseDateByXCentries(short XCentries);

	static clsDate IncreaseDateByMillennuim(clsDate& Date);
	clsDate IncreaseDateByMillennuim();

	//     D E C R E A S E    D A T E

	static bool IsFirstDayInMonth(clsDate Date);
	bool IsFirstDayInMonth();

	static bool IsFirstMonthInYear(clsDate Date);


	static clsDate DecreaseDateByOneDay(clsDate& Date);
	clsDate DecreaseDateByOneDay();

	static clsDate DecreaseDateByXDays(clsDate& Date, short XDays);
	clsDate DecreaseDateByXDays(short XDays);

	static clsDate DecreaseDateByOneWeek(clsDate& Date);
	clsDate DecreaseDateByOneWeek();

	static clsDate DecreaseDateByXWeeks(clsDate& Date, short XWeeks);
	clsDate DecreaseDateByXWeeks(short XWeeks);

	static clsDate DecreaseDateByOneMonth(clsDate& Date);
	clsDate DecreaseDateByOneMonth();

	static clsDate DecreaseDateByXMonths(clsDate& Date, short XMonths);
	clsDate DecreaseDateByXMonths(short XMonths);

	static clsDate DecreaseDateByOneYear(clsDate& Date);
	clsDate DecreaseDateByOneYear();

	static clsDate DecreaseDateByXYears(clsDate& Date, short XYears);
	clsDate DecreaseDateByXYears(short XYears);

	static clsDate DecreaseDateByOneDecade(clsDate& Date);
	clsDate DecreaseDateByOneDecade();

	static clsDate DecreaseDateByXDecades(clsDate& Date, short XDecades);
	clsDate DecreaseDateByXDecades(short XDecades);

	static clsDate DecreaseDateByOneCentry(clsDate& Date);
	clsDate DecreaseDateByOneCentry();

	static clsDate DecreaseDateByXCentries(clsDate& Date, short XCentries);
	clsDate DecreaseDateByXCentries(short XCentries);

	static clsDate DecreaseDateByOneMillennium(clsDate& Date);
	clsDate DecreaseDateByOneMillennium();

	static bool IsEndOfWeek(clsDate Date);
	bool IsEndOfWeek();

	static bool IsWeekEnd(clsDate Date);
	bool IsWeekEnd();

	static bool IsBusinessDay(clsDate Date);
	bool IsBusinessDay();

	static short DaysUntilEndOfWeek(clsDate Date);
	short DaysUntilEndOfWeek();

	static short DaysUntilEndOfMonths(clsDate Date);
	short DaysUntilEndOfMonths();

	static short DaysUntilEndOfYear(clsDate Date);
	short DaysUntilEndOfYear();

	static short CalculateVacationDays(clsDate _DateFrom, clsDate _DateTo, bool IncludeLastDay = true);
	short CalculateVacationDays(clsDate _DateTo, short IncludeLastDay = true);

	static clsDate CalculateVacationReturnDate(clsDate _DateFrom, short VacationDays);
	clsDate CalculateVacationReturnDate(short VacationDays);

	static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2);
	bool IsDate1AfterDate2(clsDate Date2);

	enum enDateStatus { eBefore = -1, eEqual = 0, eAfter = 1 };

	static enDateStatus CompareDate(clsDate Date1, clsDate Date2);
	enDateStatus CompareDate(clsDate Date2);

	static string GetStringDate(clsDate Date,bool FullDate=false);
	string GetStringDate();
	static void Print(clsDate Date);
	void Print();


	//Operator OverLoading :)
	bool operator<(const clsDate&)const;
	bool operator>(const clsDate&)const;

	bool operator==(const clsDate&)const;
};
