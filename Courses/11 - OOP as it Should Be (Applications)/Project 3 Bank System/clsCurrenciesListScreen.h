#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"


class clsCurrenciesListScreen: protected clsScreen
{

	static void _PrintCurrencyLine(clsCurrency Currency)
	{
		cout << "\n\t\t" <<
			"| " << left << setw(30) << Currency.Country <<
			"| " << left << setw(8) << Currency.CurrencyCode <<
			"| " << left << setw(45) << Currency.CurrencyName<<
			"| " << left << setw(10) << Currency.Rate << "|";
	}

public:

	static void ShowCurrenciesListScreen()
	{
		vector <clsCurrency> vCurrency = clsCurrency::GetCurrenciesList();

		string SubHeader = '(' + to_string(vCurrency.size()) + ") Currencies";
		_DrawScreenHeader("Currencies List Screen", SubHeader);
		
		
		
			cout << "\n\t\t------------------------------------------------------------------------------------------------------\n";
			

			if (vCurrency.size() > 0)
			{
				cout << "\t\t" <<
					"| " << left << setw(30) << "Country" <<
					"| " << left << setw(8) << "Code" <<
					"| " << left << setw(45) << "Name" <<
					"| " << left << setw(10) << "Rate(1$) " << "|";
				cout << "\n\t\t------------------------------------------------------------------------------------------------------";
				for (clsCurrency& C : vCurrency)
					_PrintCurrencyLine(C);
			}
			else
				cout << "\t\t|\t\t\t    No Currencies Available In the System!  \t\t\t\t\t|";
		
	cout << "\n\t\t------------------------------------------------------------------------------------------------------\n";

	
	}

};

