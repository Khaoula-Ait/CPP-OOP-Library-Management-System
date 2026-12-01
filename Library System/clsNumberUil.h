#pragma once
#include<iostream>

#include<cstdlib>
using namespace std;

template<class T>
class clsNumberUil 
{
	static void Srand()
	{
		srand((unsigned)time(NULL));
	}

public:

	static int GenerateARandomNumber(int From,int To)
	{
		clsNumberUil::Srand();
		return rand()%(To-From+1)+From;
	}

	
	static T GenerateARandomNumberInRange(T From,T To)
	{
		T Num = (T)GenerateARandomNumber((int)From, (int)To);
		T Denu = (T)(1 / Num);
		return (T) (Num+ Denu);
	}

	static void Formating(const char* Type,int Digits,T Num)
	{
		if (Type == "%0*d")
			printf(Type,Digits,Num);

		if (Type == "%.*f")
			printf(Type, Digits,Num);
	}

	static void Swap(T& Num1, T& Num2)
	{
		T Tem = Num1;
		Num1 = Num2;
		Num2 = Tem;
	}

	static bool IsEven(T Num)
	{
		return (Num % 2 == 0);
	}

	static bool IsOdd(T Num)
	{
		return !(Num % 2 == 0);
	}

	static bool IsNumberBetween(T Num, T From, T To)
	{
		return (Num >= From && Num <= To);
	}
	
	static bool IsPrime(T Num)
	{
		T Mid = (int)(Num / 2);
		for (int i = 2; i < Mid; i++)
		{
			if (Num % i == 0)
				return false;
		}
		return true;
	}

	static T Sum(T Num1, T Num2)
	{
		return Num1 + Num2;
	}
	static T Sub(T Num1, T Num2)
	{
		return Num1 - Num2;
	}
	static Multiply(T Num1, T Num2)
	{
		return Num1 * Num2;
	}
	static Divide(T Num1, T Num2)
	{
		return (Num1 / Num2);
	}
	
	static T Max(T Num1, T Num2)
	{
		return (Num1 >= Num2:Num1 ? Num2);
	}
	static T Min(T Num1, T Num2)
	{
		return (Num1 <= Num2:Num1 ? Num2);
	}

	static T Max(T Num1, T Num2, T Num3)
	{
		return (Num1 > Num2) ? (Num1 > Num3) ? Num1 : Num3):((Num2 > Num3) ? Num2 : Num3);		
	}

	static T Min(T Num1, T Num2, T Num3)
	{
		return (Num1 < Num2)? ((Num1 < Num3)?Num1: Num3):((Num2<Num3)?Num2:Num3);	
	}


};

