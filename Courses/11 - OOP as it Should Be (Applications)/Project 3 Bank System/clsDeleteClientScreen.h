#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "F://Documents/MyCodingJourney/Courses/11 - OOP as it Should Be (Applications)/Project 2 Input and Validation Library/clsInputValidate.h"

class clsDeleteClientScreen: protected clsScreen
{
private:
	static void _PrintClient(clsBankClient Client)
	{
		cout << "\n\n\t\t\t\t\t" << "\tClient Card\n";
		cout << "\t\t\t\t\t" << "----------------------------\n";
		cout << "\t\t\t\t\t" << "First Name : " << Client.FirstName << '\n';
		cout << "\t\t\t\t\t" << "Last Name  : " << Client.LastName << '\n';
		cout << "\t\t\t\t\t" << "Full Name  : " << Client.FullName() << '\n';
		cout << "\t\t\t\t\t" << "Acc. Number: " << Client.AccountNumber << '\n';
		cout << "\t\t\t\t\t" << "Email      : " << Client.Email << '\n';
		cout << "\t\t\t\t\t" << "Phone      : " << Client.Phone << '\n';
		cout << "\t\t\t\t\t" << "PIN Code   : " << Client.PINCode << '\n';
		cout << "\t\t\t\t\t" << "Balance    : " << Client.Balance << '\n';
		cout << "\t\t\t\t\t" << "----------------------------\n";
	}

public:

	static void ShowDeleteClientScreen()
	{
		if (!CheckAccessRight(clsUser::pDeleteClient))
			return;

		_DrawScreenHeader("\t Delete Client");

		cout << "\t\t\t\t\t" << "Enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\t\t\t\t\t" << "The Account Number not Exist: \n";
			cout << "\t\t\t\t\t" << "Enter Account Number: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClient(Client);

		char Answer = 'N';

		cout << "\t\t\t\t" << "Are you sure do you want to delete this client (Y/N): ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			if (Client.Delete())
				cout << "\t\t\t\t\t" << "Client Deleted Successfully.\n";
			
			else
				cout << "\t\t\t\t\t" << "Error, Client Not Deleted!\n";
		}

	
	}

	
};

