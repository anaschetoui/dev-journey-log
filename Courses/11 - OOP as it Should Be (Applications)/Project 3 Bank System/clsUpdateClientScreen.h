#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"


class clsUpdateClientScreen: protected clsScreen
{
private:
	static void _ReadClientInfo(clsBankClient& Client)
	{
		system("CLS");
		_DrawScreenHeader("   Update Client");

		cout << "\t\t\t\t\t" << "Enter First Name: ";
		Client.FirstName = clsInputValidate::ReadString();


		cout << "\t\t\t\t\t" << "Enter Last Name: ";
		Client.LastName = clsInputValidate::ReadString();


		cout << "\t\t\t\t\t" << "Enter Email: ";
		Client.Email = clsInputValidate::ReadString();

		cout << "\t\t\t\t\t" << "Enter Phone: ";
		Client.Phone = clsInputValidate::ReadString();

		cout << "\t\t\t\t\t" << "Enter PIN Code: ";
		Client.PINCode = clsInputValidate::ReadString();

		cout << "\t\t\t\t\t" << "Enter Balance: ";
		Client.Balance = clsInputValidate::ReadDoubleNumber();

	}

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

	static void ShowUpdateClientScreen()
	{
		if (!CheckAccessRight(clsUser::pUpdateClient))
			return;

		_DrawScreenHeader("   Update Client");
		cout << "\t\t\t\t\t" << "Enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\t\t\t\t\t" << "Account Number Not Exist.\n" <<
				"\t\t\t\t\t" << "Enter different Account Number: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		cout << "\n\n";
		_PrintClient(Client);

		char Answer = 'N';

		cout << "\t\t\t\t" << "Are you sure you want to update this client (Y/N): ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			_ReadClientInfo(Client);
			

			clsBankClient::enSaveResults Save = Client.Save();

			switch (Save)
			{
			case clsBankClient::enSaveResults::svSucceeded:
				system("CLS");
				_DrawScreenHeader("   Update Client");
				cout <<  "\t\t\t\t" << "Account Updated Successfully.\n\n";
				_PrintClient(Client);
				break;

			case clsBankClient::enSaveResults::svFailedEmptyObject:
				cout << "\t\t\t\t" << "Account Not Updated.";
				break;
			}
			

		}


	}

};

