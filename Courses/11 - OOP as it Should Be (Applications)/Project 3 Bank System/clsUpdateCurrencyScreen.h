#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"

class clsUpdateCurrencyScreen :protected clsScreen
{
private :

	static void _PrintCard(clsCurrency Currency)
	{
		cout << "\n\t\t\t\t\t       Currency Card";
		cout << "\n\t\t\t\t\t--------------------------";
		cout << "\n\t\t\t\t\tCountry  : " << Currency.Country;
		cout << "\n\t\t\t\t\tCode     : " << Currency.CurrencyCode;
		cout << "\n\t\t\t\t\tName     : " << Currency.CurrencyName;
		cout << "\n\t\t\t\t\tRate(1$) : " << Currency.Rate;
		cout << "\n\t\t\t\t\t--------------------------\n";
	}


public:

	static void ShowUpdateCurrencyScreen()
	{
		_DrawScreenHeader("Update Currency Screen");

		cout << "\n\t\t\t\t\t  Enter Country Code: ";
		string CountryCode = clsInputValidate::ReadString();


		while (!clsCurrency::IsCurrencyExist(CountryCode))
		{
			cout << "\n\t\t\t\t\tWrong Code.\n";
			cout << "\t\t\t\t\t  Enter Country Code: ";
			CountryCode = clsInputValidate::ReadString();
		}

		clsCurrency Currency = clsCurrency::FindByCode(CountryCode);

		_PrintCard(Currency);

		cout << "\n\t\t\t\tAre you sure you want to update this rate: ";
		char Answer = 'n';
		cin>> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			cout << "\n\t\t\t\t\tEnter New Rate: ";
			double NewRate = clsInputValidate::ReadDoubleNumber();
			Currency.UpdateRate(NewRate);
			cout << "\n\n\t\t\t\t   Currency Rate Updated Successfully\n";
			_PrintCard(Currency);
		}


	}
};

