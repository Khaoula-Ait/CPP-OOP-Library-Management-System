#pragma once
#include<iostream>
using namespace std;

class clsLibraryArea
{
private:

	string _AreaName = "";
	
	string _Location = "";
	
	static short _MaxSeatingCapacity;
	static short _CurrentlyInside;

public:

	clsLibraryArea(string AreaName, short MaxSeatingCapacity, string Location)
	{
		_AreaName = AreaName;
		_MaxSeatingCapacity = MaxSeatingCapacity;
		_Location = Location;
	}


	//Getters //Setters 

	string AreaName()const
	{
		return _AreaName;
	}
	void AreaName(string AreaName)
	{
		_AreaName = AreaName;
	}


	static short MaxSeatingCapacity()
	{
		return _MaxSeatingCapacity;
	}
	static void MaxSeatingCapacity(short MaxSeatingCapacity)
	{
		_MaxSeatingCapacity = MaxSeatingCapacity;
	}

	string  Location()const
	{
		return _Location;
	}
	void Location(string Location)
	{
		_Location = Location;
	}

	static short CurrentlyInside()
	{
		return _CurrentlyInside;
	}
	static void CurrentlyInside(short CurrentlyInside)
	{
		_CurrentlyInside = CurrentlyInside;
	}

	static short GetAvailabaleSeats()
	{
		return MaxSeatingCapacity() - CurrentlyInside();
	}


};

