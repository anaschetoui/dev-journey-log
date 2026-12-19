#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "F:/Documents/MyCodingJourney/Courses/10 - OOP as it Should Be (Concepts)/17 - Projects/P02 - Date Library Project/clsDate.h"

using namespace std;


class clsInputValidate
{
public:

	static bool IsNumberBetween(int Number, int From, int To)
	{
		return Number >= From && Number <= To;

	}

	static bool IsNumberBetween(short Number, short From, short To)
	{
		return Number >= From && Number <= To;

	}

	static bool IsNumberBetween(double Number, double From, double To)
	{
		return Number >= From && Number <= To;
	}

	static bool IsNumberBetween(float Number, float From, float To)
	{
		return Number >= From && Number <= To;

	}

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		return (clsDate::IsDate1AfterDate2(Date, From) && clsDate::IsDate1BeforeDate2(Date, To))
			||
			clsDate::isDate1EqualtoDate2(Date, From) || clsDate::isDate1EqualtoDate2(Date, To);
	}

	static int ReadIntNumber(string Message = "Invalid number.Enter a valid one: ")
	{
		int Number = 0;
		cin >> Number;

		while (cin.fail())
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << Message;
			cin >> Number;
		}

		return Number;


	}

    static short ReadShortNumber(string Message = "Invalid number.Enter a valid one: ")
    {
        short Number = 0;
        cin >> Number;

        while (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << Message;
            cin >> Number;
        }

        return Number;
    }


	static double ReadDoubleNumber(string Message = "Invalid number. Please enter a valid one: ")
	{
		double Number = 0;
		cin >> Number;

		while (cin.fail()) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << Message;
			cin >> Number;
		}

		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, string Message = "Number is not within range")
	{


		int Num = ReadIntNumber();

		while (!IsNumberBetween(Num, From, To))
		{
			cout << Message;
			Num = ReadIntNumber();
		}

		return Num;
	}


    static short ReadShortNumberBetween(short From, short To, string Message = "Number is not within range")
    {
        short Num = ReadShortNumber();

        while (!IsNumberBetween(Num, From, To))
        {
            cout << Message;
            Num = ReadShortNumber();
        }

        return Num;
    }

	static double ReadDoubleNumberBetween(double From, double To, string Message = "Number is not within range")
	{


		double Num = ReadDoubleNumber();

		while (!IsNumberBetween(Num, From, To))
		{
			cout << Message << endl;;
			Num = ReadDoubleNumber();
		}

		return Num;
	}

	static string ReadString()
	{
		string  Str = "";
	
		getline(cin >> ws, Str);
		return Str;
	}

	static bool IsValidDate(clsDate Date)
	{
		return Date.IsValid();
	}

    static string NumberToText(long long Number)
    {
        if (Number < 0 || Number > 2147483647LL)
            return "Out of range";

        if (Number == 0)
            return "Zero";

        if (Number == 1)
            return "One";
        if (Number == 2)
            return "Two";
        if (Number == 3)
            return "Three";
        if (Number == 4)
            return "Four";
        if (Number == 5)
            return "Five";
        if (Number == 6)
            return "Six";
        if (Number == 7)
            return "Seven";
        if (Number == 8)
            return "Eight";
        if (Number == 9)
            return "Nine";
        if (Number == 10)
            return "Ten";
        if (Number == 11)
            return "Eleven";
        if (Number == 12)
            return "Twelve";
        if (Number == 13)
            return "Thirteen";
        if (Number == 14)
            return "Fourteen";
        if (Number == 15)
            return "Fifteen";
        if (Number == 16)
            return "Sixteen";
        if (Number == 17)
            return "Seventeen";
        if (Number == 18)
            return "Eighteen";
        if (Number == 19)
            return "Nineteen";
        if (Number == 20)
            return "Twenty";
        if (Number == 30)
            return "Thirty";
        if (Number == 40)
            return "Forty";
        if (Number == 50)
            return "Fifty";
        if (Number == 60)
            return "Sixty";
        if (Number == 70)
            return "Seventy";
        if (Number == 80)
            return "Eighty";
        if (Number == 90)
            return "Ninety";

        if (Number <= 99)
        {
            long long Reminder = Number % 10;
            Number = (Number / 10) * 10;

            return NumberToText(Number) + " " + NumberToText(Reminder);
        }

        if (Number <= 999)
        {
            long long Reminder = Number % 100;
            Number = Number / 100;

            if (Reminder == 0)
                return NumberToText(Number) + " Hundred";

            return NumberToText(Number) + " Hundred " + NumberToText(Reminder);
        }

        if (Number <= 999999)
        {
            long long Reminder = Number % 1000;
            Number = Number / 1000;

            if (Reminder == 0)
                return NumberToText(Number) + " Thousand";

            return NumberToText(Number) + " Thousand " + NumberToText(Reminder);
        }

        if (Number <= 999999999)
        {
            long long Reminder = Number % 1000000;
            Number = Number / 1000000;

            if (Reminder == 0)
                return NumberToText(Number) + " Million";

            return NumberToText(Number) + " Million " + NumberToText(Reminder);
        }

        if (Number <= 2147483647LL)
        {
            long long Reminder = Number % 1000000000;
            Number = Number / 1000000000;

            if (Reminder == 0)
                return NumberToText(Number) + " Billion";

            return NumberToText(Number) + " Billion " + NumberToText(Reminder);
        }

        return "Out of range";
    }

    static string NumberToText(double Number)
    {
        if (Number < 0)
            return "Negative " + NumberToText(-Number);

        if (Number > 2147483647.0)
            return "Out of range";

        long long IntegerPart = (long long)Number;

        string Text = NumberToText(IntegerPart);

        double DecimalPart = Number - IntegerPart;

        if (DecimalPart > 0)
        {
            Text += " Point";

            while (DecimalPart > 0.0000001)
            {
                DecimalPart *= 10;

                int Digit = (int)DecimalPart;

                Text += " " + NumberToText((long long)Digit);

                DecimalPart -= Digit;

                if (DecimalPart < 0.0000001)
                    DecimalPart = 0;
            }
        }

        return Text;
    }

};

