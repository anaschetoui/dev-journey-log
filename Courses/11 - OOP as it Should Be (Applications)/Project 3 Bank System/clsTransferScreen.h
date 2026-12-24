#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsWithdrawScreen.h"



class clsTransferScreen :protected clsScreen
{

private:

	static void _PrintCard(clsBankClient Client)
	{
		cout << "\n\t\t\t\t\t" << "\tClient Card\n";
		cout << "\t\t\t\t\t" << "-------------------------------\n";
		cout << "\t\t\t\t\t" << "FullName      : " << Client.FullName() << '\n';
		cout << "\t\t\t\t\t" << "Acc.Number    : " << Client.AccountNumber << '\n';
		cout << "\t\t\t\t\t" << "Balance       : " << Client.Balance << '\n';
		cout << "\t\t\t\t\t" << "-------------------------------\n\n";
	}

	static string _ReadAccountNumber(string Message = "Enter Account Number: ")
	{
		cout << "\t\t\t\t" << Message;
		string Account = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(Account))
		{
			cout << "\t\t\t\t\t" << "Account Number Not Exist.\n" <<
				"\t\t\t\t\t" << "Enter different Account Number: ";
			Account = clsInputValidate::ReadString();
		}
		return Account;
	}

	static double _ReadAmount(clsBankClient Client1)
	{
		cout << "\n\t\t\t\t\t" << "Enter Transfer Amount: ";
		double Amount = clsInputValidate::ReadDoubleNumber();

		while(Amount > Client1.Balance)
		{
			cout << "\n\t\t\t\t\t" << "Amount Exceeds the available Balance.\n" <<
				"\t\t\t\t\t" << "Enter another Amount: ";
			Amount = clsInputValidate::ReadDoubleNumber();
		}
		return Amount;
	}

public:

	static void ShowTransferScreen()
	{
		_DrawScreenHeader(" Transfer Screen");
		
		string Account1 = _ReadAccountNumber("Enter Account Number to transfer from: ");
		clsBankClient Client1 = clsBankClient::Find(Account1);
		_PrintCard(Client1);

		cout << "\n\n";
		
		string Account2 = _ReadAccountNumber("Enter Account Number to transfer to: ");

		while (Account1 == Account2)
		{
			cout << "\n\t\t\t\t\t" << "   Account Same as Before.\n";
			Account2 = _ReadAccountNumber("\tEnter different Account Number: ");
		}

		clsBankClient Client2 = clsBankClient::Find(Account2);
		_PrintCard(Client2);

		double Amount = _ReadAmount(Client1);
			

		char Answer = 'N';

		cout << "\n\t\t\t\t" << "Are you sure you want to perform this operation (Y/N): ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			if (Client1.Transfer(Amount,Client2))
			{
				system("CLS");
				_DrawScreenHeader(" Transfer Screen");
				cout << "\t\t\t\t\t" << "Transer done successfully\n";
				Client1.SaveTransactionsLog(Client2, Amount);
				_PrintCard(Client1);
				_PrintCard(Client2);

			}
			else
			{
				system("CLS");
				_DrawScreenHeader(" Transfer Screen");
				cout << "\nTransfer Faild \n";
			}
		}

			
			
		
	}
};

