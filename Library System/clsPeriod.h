#pragma once
#include<iostream>
#include"clsDate.h"
using namespace std;

class clsPeriod
{
private:

	clsDate _DateFrom;
	clsDate _DateTo;

public:

	clsPeriod(){}

	clsPeriod(clsDate DateFrom, clsDate DateTo)
	{
		_DateFrom = DateFrom;
		_DateTo = DateTo;
	}

	clsPeriod(string Period  /*" From-To "*/)
	{
		vector<string>vPeriod = clsString::Split(Period, "-");
		clsPeriod(vPeriod[0], vPeriod[1]);
	}
	clsPeriod(string SDateFrom, string SDateTo)
	{
		_DateFrom = clsDate(SDateFrom);
		_DateTo = clsDate(SDateTo);
	}

	clsPeriod(short DayDateFrom, short MonthDateFrom, short YearDateFrom, short DayDateTo, short MonthDateTo, short YearDateTo)
	{
		_DateFrom = clsDate(DayDateFrom, MonthDateFrom, YearDateFrom);
		_DateTo = clsDate(DayDateTo, MonthDateTo, YearDateTo);
	}

	clsDate GetDateFrom()
	{
		return _DateFrom;
	}
	void SetDateFrom(clsDate DateFrom)
	{
		_DateFrom = DateFrom;
	}

	clsDate GetDateTo()
	{
		return _DateTo;
	}
	void SetDateTo(clsDate DateTo)
	{
		_DateTo = DateTo;
	}

	static bool IsPeriod1BeforePeriod2(clsPeriod P1, clsPeriod P2)
	{
		return clsDate::CompareDate(P1.GetDateTo(), P2.GetDateFrom()) == clsDate::enDateStatus::eBefore;
	}
	bool IsPeriod1BeforePeriod2(clsPeriod P2)
	{
		return IsPeriod1BeforePeriod2(*this, P2);
	}

	static bool IsPeriod1AfterPerios2(clsPeriod P1, clsPeriod P2)
	{
		return clsDate::CompareDate(P1.GetDateFrom(), P2.GetDateTo()) == clsDate::enDateStatus::eAfter;
	}
	bool IsPeriod1AfterPerios2(clsPeriod P2)
	{
		return  IsPeriod1AfterPerios2(*this, P2);
	}

	static bool IsPeriod1EqualsPeriod2(clsPeriod P1, clsPeriod P2)
	{
		return (
			clsDate::CompareDate(P1.GetDateFrom(), P2.GetDateFrom()) == clsDate::enDateStatus::eEqual
			&&
			clsDate::CompareDate(P1.GetDateTo(), P2.GetDateTo()) == clsDate::enDateStatus::eEqual
			);
	}

	enum enPeriodStatus {eBefore=-1,eEqual=0,eAfter=1};

	static enPeriodStatus ComparePeriods(clsPeriod P1, clsPeriod P2)
	{
		if (IsPeriod1AfterPerios2(P1, P2))
			return enPeriodStatus::eAfter;
		if (IsPeriod1BeforePeriod2(P1, P2))
			return enPeriodStatus::eBefore;
		if (IsPeriod1EqualsPeriod2(P1, P2))
			return enPeriodStatus::eEqual;
	}
	enPeriodStatus ComparePeriods(clsPeriod P2)
	{
		return  ComparePeriods(*this, P2);
	}

	static bool IsPeriod1WithinPeriod2(clsPeriod P1, clsPeriod P2)
	{
		return (
			clsDate::CompareDate(P1.GetDateFrom(), P2.GetDateFrom()) == clsDate::enDateStatus::eAfter
			&&
			clsDate::CompareDate(P1.GetDateTo(), P2.GetDateTo()) == clsDate::enDateStatus::eBefore
			);
	}



	static bool IsOverLapPeriod(clsPeriod P1, clsPeriod P2)
	{
		if (clsDate::CompareDate(P1.GetDateTo(), P2.GetDateFrom())==clsDate::enDateStatus::eBefore
			||
			clsDate::CompareDate(P1.GetDateFrom(),P2.GetDateTo())==clsDate::enDateStatus::eAfter
			)
			return false;
		else
			return true;
	}
	bool IsOverLapPeriod(clsPeriod P2)
	{
		return IsOverLapPeriod(*this, P2);
	}

	static short CalculatePeriodLengthInDays(clsPeriod P,bool IncludeLastDay=true)
	{
		return clsDate::GetDiffrenceInDays(P._DateFrom, P._DateTo,IncludeLastDay);
	}
	short CalculatePeriodLengthInDays()
	{
		return CalculatePeriodLengthInDays(*this);
	}

	static bool IsDateWithinPeriod(clsPeriod P, clsDate Date)
	{

		if (clsDate::CompareDate(P.GetDateFrom(), Date) == clsDate::enDateStatus::eEqual 
			||
			clsDate::CompareDate(P.GetDateTo(), Date) == clsDate::enDateStatus::eEqual
			)
			return true;

		if (clsDate::IsDate1BeforeDate2(P._DateFrom, Date)
			&&
			clsDate::IsDate1AfterDate2(P._DateTo, Date)
			)
			return true;
			
		return false;
	}
	bool IsDateWithinPeriod(clsDate Date)
	{
		return IsDateWithinPeriod(*this, Date);
	}
	

	static bool IsDateWithinPeriodUsingConterExample(clsPeriod P, clsDate Date)
	{
		return !(
			clsDate::CompareDate(Date,P.GetDateFrom()) == clsDate::enDateStatus::eBefore
			||
			clsDate::CompareDate(Date,P.GetDateTo()) == clsDate::enDateStatus::eAfter
			);
	}
	bool IsDateWithinPeriodUsingConterExample(clsDate Date)
	{
		 return IsDateWithinPeriodUsingConterExample(*this, Date);
	}




	static short CountOverLapDays(clsPeriod P1, clsPeriod P2)
	{
		if (!IsOverLapPeriod(P1, P2))
			return 0;

		if (
			clsDate::CompareDate(P1.GetDateFrom(), P2.GetDateFrom()) == clsDate::enDateStatus::eEqual
			||
			clsDate::CompareDate(P1.GetDateTo(), P2.GetDateTo()) == clsDate::enDateStatus::eEqual
			)
			return 1;


		if (ComparePeriods(P1, P2) == enPeriodStatus::eEqual)
			return CalculatePeriodLengthInDays(P1);

		if (IsPeriod1WithinPeriod2(P1, P2))
			return CalculatePeriodLengthInDays(P1);

		if (IsPeriod1WithinPeriod2(P2, P1))
			return CalculatePeriodLengthInDays(P2);


		short OverLapDaysCounter = 0;

		if (clsDate::CompareDate(P1.GetDateFrom(), P2.GetDateFrom()) == clsDate::enDateStatus::eBefore)
		{
			clsDate Date = P2.GetDateFrom();
			while (clsDate::CompareDate(Date,P1.GetDateTo())==clsDate::enDateStatus::eBefore)
			{
				clsDate::IncreaseDateByOnDay(Date);
				++OverLapDaysCounter;

			}
			return ++OverLapDaysCounter;
		}
		
		if (clsDate::CompareDate(P2.GetDateFrom(), P1.GetDateFrom()) == clsDate::enDateStatus::eBefore)
		{
			clsDate Date = P1.GetDateFrom();
			while (clsDate::CompareDate(Date, P2.GetDateTo()) == clsDate::enDateStatus::eBefore)
			{
				clsDate::IncreaseDateByOnDay(Date);
				++OverLapDaysCounter;

			}
			return ++OverLapDaysCounter;
		}
		return 0;
	}
	short CountOverLapDays(clsPeriod P2)
	{
		return CountOverLapDays(*this, P2);
	}

};

