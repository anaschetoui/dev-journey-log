#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyScreen.h"
#include "clsCurrencyCalculatorScreen.h"

class clsCurrencyExchange : protected clsScreen
{
	enum enCurrencyExchangeMenuOptions
	{
		eList = 1,
		eFind = 2,
		eUpdate = 3,
		eCurrencyCalculator = 4,
		eMainMenu = 5

	};

	static void _ShowCurrenciesListScreen()
	{
		clsCurrenciesListScreen::ShowCurrenciesListScreen();
	}
	static void _ShowFindCurrencyScreen()
	{
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}

	static void _ShowUpdateCurrencyScreen()
	{
		clsUpdateCurrencyScreen::ShowUpdateCurrencyScreen();
	}

	static void _ShowCurrencyCalculatorScreen()
	{
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}
	
	static void _GoBackToCurrencyExchangeMenu()
	{
		cout << "\n" << setw(30) << "" << "Press Any Button to Go Back to Currency Exchange Menu....";
		system("pause > 0");
		ShowCurrencyExchangeScreen();
	}

	static void _PerformCurrencyExchangeMenu(enCurrencyExchangeMenuOptions Option)
	{

		switch (Option)
		{
		case enCurrencyExchangeMenuOptions::eList:
			system("CLS");
			_ShowCurrenciesListScreen();
			_GoBackToCurrencyExchangeMenu();
			break;
		case enCurrencyExchangeMenuOptions::eFind:
			system("CLS");
			_ShowFindCurrencyScreen();
			_GoBackToCurrencyExchangeMenu();
			break;
		case enCurrencyExchangeMenuOptions::eUpdate:
			system("CLS");
			_ShowUpdateCurrencyScreen();
			_GoBackToCurrencyExchangeMenu();
			break;
		case enCurrencyExchangeMenuOptions::eCurrencyCalculator:
			system("CLS");
			_ShowCurrencyCalculatorScreen();
			_GoBackToCurrencyExchangeMenu();
			break;
		case enCurrencyExchangeMenuOptions::eMainMenu:
			break;

		}

	}

public :

	static void ShowCurrencyExchangeScreen()
	{
		system("CLS");
		_DrawScreenHeader("Currency Exchange Screen");


		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(32) << left << "" << "\tCurrency Exchange Menu\n";
		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(37) << left << "" << "[1] List Currencies.\n";
		cout << setw(37) << left << "" << "[2] Find Currency.\n";
		cout << setw(37) << left << "" << "[3] Update Rate.\n";
		cout << setw(37) << left << "" << "[4] Currency Calculator.\n";
		cout << setw(37) << left << "" << "[5] Main Menu.\n";
		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(32) << left << "" << "Choose what do you want to do [1 to 5]: ";

		_PerformCurrencyExchangeMenu((enCurrencyExchangeMenuOptions)clsInputValidate::ReadShortNumberBetween(1, 5));
	}

};

