#pragma once
#include "clsScreen.h"
#include "F:\Documents\MyCodingJourney\Courses\11 - OOP as it Should Be (Applications)\Project 2 Input and Validation Library\clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyExchange.h"
#include "Global.h"

class clsMainScreen : protected clsScreen
{

	enum enMenuOptions
	{
		eListClients = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient = 4,
		eFindClient = 5, eTransactions = 6, eManageUsers = 7, eLoginRigster = 8, eCurrency = 9, eExit = 10
	};


	static short _ReadMenuOption()
	{

		return clsInputValidate::ReadShortNumberBetween(1, 10, "\t\t\t\tInvalid Number, Enter a Number between [1 to 10]: ");
	}

	static void _GoBackToMainMenu()
	{
		cout << "\n\t\t\t\t" << "Press Any Key to go Back to the Main Menu...";
		system("pause > 0");
		ShowMainMenu();
	}

	static void _ShowClients()
	{
		system("CLS");
		clsClientListScreen::ShowClientsList();
	}

	static void _AddNewClient()
	{
		system("CLS");
		clsAddNewClientScreen::ShowAddClientScreen();
	}

	static void _DeleteClient()
	{
		system("CLS");
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}

	static void _UpdateClient()
	{
		system("CLS");
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}

	static void _FindClient()
	{
		system("CLS");
		clsFindClientScreen::ShowFindClientScreen();

	}

	static void _Transactions()
	{
		system("CLS");
		clsTransactionsScreen::ShowTransactionsScreen();
	}

	static void _ManageUsers()
	{
		system("CLS");
		clsManageUsersScreen::ShowManageUsersMenuScreen();
	}

	static void _ShoweLoginRigster()
	{
		system("CLS");
		clsLoginRegisterScreen::ShoweLoginRigsterScreen();

	}

	static void _ShowCurrencyExchange()
	{
		system("CLS");
		clsCurrencyExchange::ShowCurrencyExchangeScreen();
	}

	static void _Logout()
	{
		system("CLS");
		CurrentUser = clsUser::Find("", "");
	}

	static void _PerfromMainMenueOption(enMenuOptions Menu)
	{
		switch (Menu)
		{
		case enMenuOptions::eListClients:
			_ShowClients();
			_GoBackToMainMenu();
			break;

		case enMenuOptions::eAddNewClient:
			_AddNewClient();
			_GoBackToMainMenu();
			break;

		case enMenuOptions::eDeleteClient:
			_DeleteClient();
			_GoBackToMainMenu();
			break;

		case enMenuOptions::eUpdateClient:
			_UpdateClient();
			_GoBackToMainMenu();
			break;

		case enMenuOptions::eFindClient:
			_FindClient();
			_GoBackToMainMenu();
			break;

		case enMenuOptions::eTransactions:
			_Transactions();
			_GoBackToMainMenu();
			break;

		case enMenuOptions::eManageUsers:
			_ManageUsers();
			_GoBackToMainMenu();
			break;

		case enMenuOptions::eLoginRigster:
			_ShoweLoginRigster();
			_GoBackToMainMenu();
			break;

		case enMenuOptions::eCurrency:
			_ShowCurrencyExchange();
			_GoBackToMainMenu();
			break;

		case enMenuOptions::eExit:
			_Logout();
			break;

		default:
			system("CLS");
			cout << "Invalid Option.\n";
			_GoBackToMainMenu();
			break;
		}
	}

public:
	static void ShowMainMenu()
	{
		system("CLS");
		_DrawScreenHeader("\t   Main Menu");

		cout <<setw(32) <<left << "" << "================================================\n";
		cout << setw(32) << left << "" << "\t\t    Main Menu\n";
		cout <<setw(32) <<left << "" << "================================================\n";
		cout << setw(37) << left << "" << "[1] Show Clients List.\n";
		cout << setw(37) << left << "" << "[2] Add New Client.\n";
		cout << setw(37) << left << "" << "[3] Delete Client.\n";
		cout << setw(37) << left << "" << "[4] Update Client info.\n";
		cout << setw(37) << left << "" << "[5] Find Client.\n";
		cout << setw(37) << left << "" << "[6] Transactions\n";
		cout << setw(37) << left << "" << "[7] Manage Users.\n";
		cout << setw(37) << left << "" << "[8] Login Rigster.\n";
		cout << setw(37) << left << "" << "[9] Currency Exchange.\n";
		cout << setw(37) << left << "" << "[10] Logout.\n";
		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(32) << left << "" << "Choose what do you want to do [1 to 10]: ";
		short Option = _ReadMenuOption();

		_PerfromMainMenueOption(enMenuOptions(Option));
		
	}
};

