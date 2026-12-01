#pragma once

using namespace std;

class clsStringInputValidation
{
public:
	static string ReadString(string Message = "\nEnter A String: " , char Char = ' ', int MinLength = 1, int MaxLength = INT_MAX);
	static string ReadEmail(string Message = "\nEnetr The Email: ");

	static string ReadStringInFormat(string Message = "\nEnter String: ", string Formate = "B###");

};
