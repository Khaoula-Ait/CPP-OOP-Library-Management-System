#pragma once
#include<iostream>
#include<string>
#include"clsString.h"
#include<vector>
using namespace std;

class clsStringUtil
{
public:

	static string ConcatinateFullName(string FullName, bool Reverse = false)
	{
		vector<string>vFullName = clsString::Split(FullName, " ");
		return (Reverse ? (vFullName[1] + vFullName[0]) : (vFullName[0] + vFullName[1]));
	}

	static string FullName(string FirstName, string LastName, bool Reverse = false)
	{
		return (Reverse ? (LastName + " " + FirstName) : (FirstName + LastName));
	}

};
