#pragma once
#include <iostream>
#include "F:/Documents/MyCodingJourney/Courses/10 - OOP as it Should Be (Concepts)/17 - Projects/P01 - String Library Project/clsString.h"
#include <fstream>
class clsCurrency
{
private:

	enum enMode
	{
		enEmpty = 0, enUpdate = 1
	};

	enMode _Mode = enEmpty;

	string _Country = "";
	string _CurrencyCode = "";
	string _CurrencyName = "";
	float _Rate = 0;


	static clsCurrency _ConvertLinetoCurrencyObject(string Line, string Seperator = "#//#")
	{
		vector <string> vCurrencyDate = clsString::vSplitString(Line, Seperator);

		return clsCurrency(enMode::enUpdate, vCurrencyDate[0], vCurrencyDate[1], vCurrencyDate[2], stod(vCurrencyDate[3]));
	}

	static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{
		return Currency.Country + Seperator +
			Currency.CurrencyCode + Seperator +
			Currency.CurrencyName + Seperator +
			to_string(Currency.Rate);
	}

	static vector<clsCurrency> _LoadCurrencysDataFromFile()
	{
		vector<clsCurrency> vCurrency;

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line = "";

			while (getline(MyFile, Line))
				vCurrency.push_back(_ConvertLinetoCurrencyObject(Line));

			MyFile.close();
		}

		return vCurrency;
	}

	static void _SaveCurrencyDataToFile(vector<clsCurrency> vCurrency)
	{
		fstream MyFile;

		MyFile.open("Currencies.txt", ios::out);

		if (MyFile.is_open())
		{
			for (clsCurrency C : vCurrency)
				MyFile << _ConvertCurrencyObjectToLine(C) << endl;

			MyFile.close();
		}
	}


	void _Update()
	{
		vector<clsCurrency> vCurrency = _LoadCurrencysDataFromFile();

		for (clsCurrency &C : vCurrency)
		{
			if (C.CurrencyCode == CurrencyCode)
			{
				C = *this;
				break;
			}
		}
		_SaveCurrencyDataToFile(vCurrency);
	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enEmpty, "", "", "", 0);
	}

	

public :

	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}


	string GetCountry()
	{
		return _Country;
	}

	__declspec(property(get = GetCountry)) string Country;

	string GetCurrencyCode()
	{
		return _CurrencyCode;
	}

	__declspec(property(get = GetCurrencyCode)) string CurrencyCode;

	string GetCurrencyName()
	{
		return _CurrencyName;
	}

	__declspec(property(get = GetCurrencyName)) string CurrencyName;


	float GetRate()
	{
		return _Rate;
	}

	__declspec(property(get = GetRate)) float Rate;

	bool IsEmpty()
	{
		return _Mode == enEmpty;
	}

	void UpdateRate(float NewRate)
	{
		_Rate = NewRate;
		_Update();
	}


	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UPPERCASE(CurrencyCode);

		fstream MyFile;

		vector<clsCurrency> vCurrency = _LoadCurrencysDataFromFile();

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			for (clsCurrency& C : vCurrency)
			{
				string CurrencyName = C.CurrencyCode;
				if (clsString::UPPERCASE(CurrencyName)== CurrencyCode)
				{
					MyFile.close();
					return C;
				}
				
			}
			MyFile.close();
		}

		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UPPERCASE(Country);

		fstream MyFile;

		vector<clsCurrency> vCurrency = _LoadCurrencysDataFromFile();

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			for (clsCurrency& C : vCurrency)
			{
				string CountryName = C.Country;
				if (clsString::UPPERCASE(CountryName) == Country)
				{
					MyFile.close();
					return C;
				}

			}
			MyFile.close();
		}

		return _GetEmptyCurrencyObject();
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency Currency = FindByCode(CurrencyCode);

		return (!Currency.IsEmpty());
	}


	static vector<clsCurrency> GetCurrenciesList()
	{
		return _LoadCurrencysDataFromFile();
	}

	double ConvertToUSD(double Amount)
	{
		return Amount / Rate;
	}

	double ConvertToOtherCurrency(double Amount, clsCurrency Currency2)
	{
		double USDAmount = ConvertToUSD(Amount);

		if (Currency2.CurrencyCode == "USD")
			return USDAmount;

		return USDAmount * Currency2.Rate;
	}

};

