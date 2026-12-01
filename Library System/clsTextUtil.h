#pragma once
#include<iostream>
using namespace std;

class clsTextUtil
{
public:

	static string ConvertFromNumToText(long long  Num)
	{
		int Abs = 0;
		Abs = abs(Num);

		if (Abs == 0)
			return "Zero";

		if (Abs >= 1 && Abs <= 19)
		{
			string SNum[] = { "","One","Tow","Three","Four","Five","Six","Seven","Eight","Nine"
			,"Ten","Eleven","Twelve","Thirteen","Fourteen","Fifteen","Sixteen","SevenTeen","Eighteen","Nineteen" };
			return SNum[Abs] + " ";
		}

		if (Abs >= 20 && Abs <= 99)
		{
			string SNum[] = { "","", "Twenty","Thirty","Fourty","Fifty","Sixty","Seventy","Eighty","Ninty" };
			return SNum[Abs / 10] + " " + ConvertFromNumToText(Num % 10);
		}

		if (Abs >= 100 && Abs <= 999)
		{
			return " One Hundred " + ConvertFromNumToText(Num % 100);
		}

		if (Abs >= 1000 && Abs <= 999999)
			return ConvertFromNumToText(Num / 1000) + " Thousand " + ConvertFromNumToText(Num % 1000);

		if (Abs >= 1000000 && Abs <= 999999999)
			return ConvertFromNumToText(Num / 1000000) + " Million " + ConvertFromNumToText(Num % 1000000);

		if (Abs > 1000000000 && Abs <= 999999999999)
		{
			return ConvertFromNumToText(Num / 1000000000) + " Billion " + ConvertFromNumToText(Num % 1000000000);
		}
	}

};