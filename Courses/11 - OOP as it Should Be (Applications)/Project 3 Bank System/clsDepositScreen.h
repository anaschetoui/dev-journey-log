#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"


class clsDepositScreen: protected clsScreen
{
private: 

	static void _PrintClient(clsBankClient Client)
	{
		cout << setw(40) << "" << "\tClient Card\n";
		cout << setw(40) << "" << "----------------------------\n";
		cout << setw(40) << "" << "First Name : " << Client.FirstName << '\n';
		cout << setw(40) << "" << "Last Name  : " << Client.LastName << '\n';
		cout << setw(40) << "" << "Full Name  : " << Client.FullName() << '\n';
		cout << setw(40) << "" << "Acc. Number: " << Client.AccountNumber << '\n';
		cout << setw(40) << "" << "Email      : " << Client.Email << '\n';
		cout << setw(40) << "" << "Phone      : " << Client.Phone << '\n';
		cout << setw(40) << "" << "PIN Code   : " << Client.PINCode << '\n';
		cout << setw(40) << "" << "Balance    : " << Client.Balance << '\n';
		cout << setw(40) << "" << "----------------------------\n";
	}

public:

	static void ShowDepositScreen()
	{
		system("CLS");
		_DrawScreenHeader("\t Deposit Screen");

		cout << setw(37) << "" << "Enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << setw(37) << "" << "Account Number [" << AccountNumber << "] Not Found.\n";
			cout << setw(37) << "" << "Enter Another Account Number: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		cout << "\n\n";

		_PrintClient(Client);

		cout << setw(37) << "" << "Enter Deposit Amount: ";
		double Amount  = clsInputValidate::ReadDoubleNumber();

		char Answer = 'n';
		cout << setw(30) << "" << "Are you sure do you want to confirm this transaction [Y/N]: ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			Client.Deposit(Amount);
			cout << setw(37) << "" << "Account Balance Updated.\n";
			cout << setw(37) << "" << "New Balance is [" << Client.Balance << "]\n";
		}

		else
		{
			cout << setw(37) << "" << "Transaction Canceled\n";
		}


	}

};

