#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"


class clsFindClientScreen: protected clsScreen
{
	static void _PrintClient(clsBankClient Client)
	{
		cout << "\t\t\t\t\t" << "\tClient Card\n";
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

	static void ShowFindClientScreen()
	{
		if(!CheckAccessRight(clsUser::pFindClient))
			return;

		_DrawScreenHeader(" Find Client");

		cout << "\t\t\t\t\t" << "Enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\t\t\t\t\t" << "Account Number Not Exist.\n" <<
				"\t\t\t\t\t" << "Enter different Account Number: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		if (!Client.IsEmpty())
		{
			cout << "\n\t\t\t\t\t\t" << "Account found !\n\n";
			_PrintClient(Client);
		}
		else
		{
			cout << "\n\t\t\t\t\t\t" << "Account Not found!\n\n";
		}
	}

};

