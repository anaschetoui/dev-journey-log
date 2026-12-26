#pragma once
#include "clsScreen.h"
#include "F:\Documents\MyCodingJourney\Courses\11 - OOP as it Should Be (Applications)\Project 2 Input and Validation Library\clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"
#include "clsMainScreen.h"





class clsTransactionsScreen : protected clsScreen
{
private :

	enum enTransactionMenuOptions
	{
		eDeposit = 1,
		eWithraw = 2,
		eTotalBalances = 3,
		eTransfer = 4,
		eTransferLog = 5,
		eMainMenu = 6

	};

	static void _GoBackToTransactionsMenu()
	{
		cout <<"\n" << setw(30) << "" << "Press Any Button to Go Back to Transactions Menu....";
		system("pause > 0");
		ShowTransactionsScreen();
	}

	static void _PerformTransactionMenu(enTransactionMenuOptions Option)
	{

		switch (Option)
		{
		case enTransactionMenuOptions::eDeposit:
			system("CLS");
			clsDepositScreen::ShowDepositScreen();
			 _GoBackToTransactionsMenu();
			 break;
		case enTransactionMenuOptions::eWithraw:
			system("CLS");
			clsWithdrawScreen::ShowWithrawScreen();
			_GoBackToTransactionsMenu();
			break;
		case enTransactionMenuOptions::eTotalBalances:
			system("CLS");
			clsTotalBalancesScreen::ShowTotalBalances();
			_GoBackToTransactionsMenu();
			break;
		case enTransactionMenuOptions::eTransfer:
			system("CLS");
			clsTransferScreen::ShowTransferScreen();
			_GoBackToTransactionsMenu();
			break;
		case enTransactionMenuOptions::eTransferLog:
			system("CLS");
			clsTransferLogScreen::ShowTransferLogScreen();
			_GoBackToTransactionsMenu();
			break;
		case enTransactionMenuOptions::eMainMenu:
			break;

		}
		
	}

public:
	
	static void ShowTransactionsScreen()
	{
		if (!CheckAccessRight(clsUser::pTransactions))
			return;

		system("CLS");
		_DrawScreenHeader("\tTrasnsactions");
		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(32) << left << "" << "\t\tTrasnsactions Menu\n";
		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(37) << left << "" << "[1] Deposit.\n";
		cout << setw(37) << left << "" << "[2] Withraw.\n";
		cout << setw(37) << left << "" << "[3] Total Balances.\n";
		cout << setw(37) << left << "" << "[4] Transfer.\n";
		cout << setw(37) << left << "" << "[5] Transfer Log.\n";
		cout << setw(37) << left << "" << "[6] Main Menu.\n";
		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(32) << left << "" << "Choose what do you want to do [1 to 6]: ";

		_PerformTransactionMenu((enTransactionMenuOptions) clsInputValidate::ReadShortNumberBetween(1,6));
	}

};

