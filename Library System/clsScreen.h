#pragma once
#include<iostream>
#include"clsUtil.h"
#include"Globale.h"
using namespace std;

class clsScreen
{
public:

	static void DrawScreenHeader(string Title, string Subtitle = "")
	{
		cout <<"\n" << clsUtil::Tabs(5) << "\033[1m" << "____________________________________________________________\n" << "\033[0m";
		cout << "\n" << clsUtil::Tabs(8) <<"\033[1m"<<Title<<"\033[0m" ;//Bold Not That Much haha*Brighten the color* 
		if (Subtitle.length()>0)
		{
			cout << "\n" << clsUtil::Tabs(7) << "   " << "\033[1m" << Subtitle << "\033[0m";
		}
		cout << "\n" << clsUtil::Tabs(5) << "\033[1m" << "____________________________________________________________\n" << "\033[0m";

	}

	static bool DrawPermissionDeniedHeader(clsLibrarian::enPermissions ScreenPermission)
	{
		if (!CurrentLibrarian.CheckScreenPermission(ScreenPermission))
		{
			cout << "\n" << clsUtil::Tabs(5) << "\033[1m" << "_________________________________________________\n" << "\033[0m";
			cout << "\n" << clsUtil::Tabs(6) << "\033[1m" << "Access Denied Please Contact Your Admin" << "\033[0m"; 
			
			cout << "\n" << clsUtil::Tabs(5) << "\033[1m" << "_________________________________________________\n" << "\033[0m";
			return true;
		}
		return false;
	}
};

