#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"


class clsCurrencyCalculatorScreen : protected clsScreen
{
private:

	static string _ReadCurrencyCode(string Message)
	{
		cout << "\t\t\t\t\t"<<Message;
		string CurrencyCode = clsInputValidate::ReadString();

		 while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		 {
			 cout << "\t\t\t\t\tCurrency Code Wrong\n";
			 cout << "\t\t\t\t\t" << Message;
			 CurrencyCode = clsInputValidate::ReadString();
		 }

		return CurrencyCode;
	}

	static double _ReadAmount()
	{
		cout << "\t\t\t\t\tEnter Amount to Exachange: ";
		double Amount = clsInputValidate::ReadDoubleNumber();

		return Amount;
	}

	static void _PrintCard(clsCurrency Currency)
	{
		cout << "\n\t\t\t\t\t--------------------------";
		cout << "\n\t\t\t\t\tCountry  : " << Currency.Country;
		cout << "\n\t\t\t\t\tCode     : " << Currency.CurrencyCode;
		cout << "\n\t\t\t\t\tName     : " << Currency.CurrencyName;
		cout << "\n\t\t\t\t\tRate(1$) : " << Currency.Rate;
		cout << "\n\t\t\t\t\t--------------------------\n";
	}

	static void _PrintCalculationsResults(double Amount, clsCurrency Currency1, clsCurrency Currency2)
	{
		cout << "\n\t\t\t\t\tConvert From:";
		_PrintCard(Currency1);

		cout << "\n\t\t\t\t\t" << Amount << ' ' << Currency1.CurrencyCode << " = " << Currency1.ConvertToUSD(Amount) << "USD\n";

		if (Currency2.CurrencyCode == "USD")
			return;
		cout << "\n\t\t\t\t\tConverting from USD To:";
		_PrintCard(Currency2);

		cout << "\n\t\t\t\t\t" << Amount << ' ' << Currency1.CurrencyCode << " = "
			<< Currency1.ConvertToOtherCurrency(Amount, Currency2) << ' ' << Currency2.CurrencyCode << "\n\n";
	}

public :
	
	static void ShowCurrencyCalculatorScreen()
	{
		char Answer = 'n';
		do
		{ 
			system("cls");

		_DrawScreenHeader("Currency Calculator Screen");

		string CurrencyCode1 = _ReadCurrencyCode("Enter Currency 1 Code: "),
			CurrencyCode2 = _ReadCurrencyCode("Enter Currency 2 Code: ");

		clsCurrency Currency1 = clsCurrency::FindByCode(CurrencyCode1),
			Currency2 = clsCurrency::FindByCode(CurrencyCode2);

		double Amount = _ReadAmount();
	
		
			_PrintCalculationsResults(Amount, Currency1, Currency2);
			cout << "\n\t\t\t\tDo you want to perform another calculation (Y/N): ";
			cin >> Answer;
		} while (Answer == 'Y' || Answer == 'y');

	}
};

