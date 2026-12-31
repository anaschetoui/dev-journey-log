#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"

class clsFindCurrencyScreen : protected clsScreen
{
	static void PrintCard(clsCurrency Currency)
	{
		cout << "\n\t\t\t\t\t       Currency Card";
		cout << "\n\t\t\t\t\t--------------------------";
		cout << "\n\t\t\t\t\tCountry  : " << Currency.Country;
		cout << "\n\t\t\t\t\tCode     : " << Currency.CurrencyCode;
		cout << "\n\t\t\t\t\tName     : " << Currency.CurrencyName;
		cout << "\n\t\t\t\t\tRate(1$) : " << Currency.Rate;
		cout << "\n\t\t\t\t\t--------------------------\n";
	}

	enum enChoice
	{
		eCode = 1, eCountry = 2
	};

	static short _ReadCoice()
	{
		
		cout << "\t\t\t\t\tFind By: [1] Code or [2] Country: ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1,2);

		return Choice;

	}

public:

	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("Find Currency Screen");

		short Choice = _ReadCoice();

		string Answer = "";
		clsCurrency Currency = clsCurrency::FindByCode("");

		switch (Choice)
		{
		case enChoice::eCode:
			cout << "\n\t\t\t\t\tEnter Currency Code: ";
			Answer = clsInputValidate::ReadString();
			Currency = clsCurrency::FindByCode(Answer);
			break;
		case enChoice::eCountry:
			cout << "\n\t\t\t\t\tEnter Country Name: ";
			Answer = clsInputValidate::ReadString();
			Currency = clsCurrency::FindByCountry(Answer);
			break;

		default:
			Currency = clsCurrency::FindByCode("");
		}

		if (!Currency.IsEmpty())
		{
			cout << "\n\t\t\t\t\t\tCurrency Found\n";
			PrintCard(Currency);
		}
		else
			cout << "\n\t\t\t\t\t       Currency Not Found\n\n";

	}
};

