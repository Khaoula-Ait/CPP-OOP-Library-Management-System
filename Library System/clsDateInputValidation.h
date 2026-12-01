#pragma once
#include<iostream>

#include"clsDate.h"
using namespace std;

class clsDateInputValidation
{

	
public:

	static bool IsDateBetween(clsDate Date, clsDate DateFrom, clsDate DateTo)
	{
		return
			(
				(clsDate::CompareDate(Date, DateFrom) == clsDate::eEqual
					||
					clsDate::CompareDate(Date, DateFrom) == clsDate::eAfter
					)
				&&
				(clsDate::CompareDate(Date, DateTo) == clsDate::eEqual
					||
					clsDate::CompareDate(Date, DateTo) == clsDate::eBefore
					)
				);
	}

	static bool IsValidDate(clsDate Date)
	{
		return clsDate::IsValid(Date);
	}

};

