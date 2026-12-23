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

public:

	static void ShowTransferScreen()
	{
		_DrawScreenHeader(" Transfer Screen");
		cout << "\t\t\t\t" << "Enter Account Number to transfer from: ";
		string Account1 = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(Account1))
		{
			cout << "\t\t\t\t\t" << "Account Number Not Exist.\n" <<
				"\t\t\t\t\t" << "Enter different Account Number: ";
			Account1 = clsInputValidate::ReadString();
		}

		clsBankClient Client1 = clsBankClient::Find(Account1);


		_PrintCard(Client1);

		cout << "\n\n";
		cout << "\t\t\t\t" << "Enter Account Number to transfer to: ";
		string Account2 = clsInputValidate::ReadString();

		
		
			while (!clsBankClient::IsClientExist(Account2) || (Account2 == Account1))
			{
				if (Account1 == Account2)
					cout << "\n\t\t\t\t\t" << "This is the same Account before.\n";
				else
					cout << "\n\t\t\t\t\t" << "Account Number Not Exist.\n";

				cout <<"\n\t\t\t\t\t" << "Enter different Account Number: ";
				Account2 = clsInputValidate::ReadString();
			}

			clsBankClient Client2 = clsBankClient::Find(Account2);

			_PrintCard(Client2);

			cout << "\n\t\t\t\t\t" << "Enter Transfer Amount: ";
			double Amount = clsInputValidate::ReadDoubleNumber();

			while (Amount > Client1.Balance)
			{
				cout << "\n\t\t\t\t\t" << "Amount Exceeds the available Balance.\n" <<
					"\t\t\t\t\t" << "Enter another Amount: ";
				Amount = clsInputValidate::ReadDoubleNumber();
			}

			char Answer = 'N';

			cout << "\t\t\t\t" << "Are you sure you want to perform this operation (Y/N): ";
			cin >> Answer;

			if (Answer == 'Y' || Answer == 'y')
			{
				if (Client1.Withraw(Amount))
				{
					system("CLS");
					_DrawScreenHeader(" Transfer Screen");
					cout << "\t\t\t\t\t" << "Transer done successfully\n";

					Client2.Deposit(Amount);
					_PrintCard(Client1);
					_PrintCard(Client2);

				}
			}

			
			
		
	}
};

