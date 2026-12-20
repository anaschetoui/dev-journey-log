#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "F:\Documents\MyCodingJourney\Courses\11 - OOP as it Should Be (Applications)\Project 2 Input and Validation Library\clsInputValidate.h"


class clsAddNewClientScreen : protected clsScreen
{
private: 

	static void _ReadClientInfo(clsBankClient& Client)
	{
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

	static void ShowAddClientScreen()
	{
		if (!CheckAccessRight(clsUser::pAddClient))
			return;

		_DrawScreenHeader("   Add New Client");
		cout << "\t\t\t\t\t" << "Enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

		while (clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\t\t\t\t\t" << "Account Number Exist.\n" <<
				"\t\t\t\t\t" << "Enter different Account Number: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

		_ReadClientInfo(NewClient);

		clsBankClient::enSaveResults SaveResult = NewClient.Save();

		switch (SaveResult)
		{
		case clsBankClient::enSaveResults::svSucceeded:
		
			system("CLS");
			_DrawScreenHeader("   Add New Client");
			cout << "\n\t\t\t\t\t" << "Account Addeded Successfully\n\n";
			_PrintClient(NewClient);
			break;
		case clsBankClient::enSaveResults::svFailedEmptyObject:
			system("CLS");
			_DrawScreenHeader("   Add New Client");
			cout << "\n\t\t\t\t\t" << "Error account was not saved because it's Empty\n\n";
			break;
		}



	}

};

