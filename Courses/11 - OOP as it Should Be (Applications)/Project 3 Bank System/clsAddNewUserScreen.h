#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "F:/Documents/MyCodingJourney/Courses/11 - OOP as it Should Be (Applications)/Project 2 Input and Validation Library/clsInputValidate.h"

class clsAddNewUserScreen : protected clsScreen
{
private:

	static void _ReadClientInfo(clsUser& User)
	{
		cout << "\t\t\t\t\t" << "Enter First Name: ";
		User.FirstName = clsInputValidate::ReadString();


		cout << "\t\t\t\t\t" << "Enter Last Name: ";
		User.LastName = clsInputValidate::ReadString();


		cout << "\t\t\t\t\t" << "Enter Email: ";
		User.Email = clsInputValidate::ReadString();

		cout << "\t\t\t\t\t" << "Enter Phone: ";
		User.Phone = clsInputValidate::ReadString();

		cout << "\t\t\t\t\t" << "Enter Password: ";
		User.Password = clsInputValidate::ReadString();

		cout << "\t\t\t\t\t" << "Enter Permissions: ";
		User.Permissions = _ReadPermissions();


	}

	static int _ReadPermissions()
	{
		int Permissions = 0;

		char Answer = 'N';

		cout << "\n\n\t\t\t\t" << "Do you want to give full access (Y/N): ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
			return clsUser::pAll;

		cout << "\n\t\t\t\t" << "Do You want to Give access to: ";


		cout << "\n\n\t\t\t\t" << "Show Client (Y/N): ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
			Permissions += clsUser::pShowClients;

		cout << "\t\t\t\t" << "Add Client (Y/N): ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
			Permissions += clsUser::pAddClient;

		cout << "\t\t\t\t" << "Delete Client (Y/N): ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
			Permissions += clsUser::pDeleteClient;

		cout << "\t\t\t\t" << "Update Client (Y/N): ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
			Permissions += clsUser::pUpdateClient;

		cout << "\t\t\t\t" << "Find Client (Y/N): ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
			Permissions += clsUser::pFindClient;

		cout << "\t\t\t\t" << "Transactions (Y/N): ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
			Permissions += clsUser::pTransactions;

		cout << "\t\t\t\t" << "Manage Users (Y/N): ";
		cin >>  Answer;
		if (Answer == 'Y' || Answer == 'y')
			Permissions += clsUser::pManageUsers;

		cout << "\t\t\t\t" << "Show Login Register (Y/N): ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
			Permissions += clsUser::pLoginRegister;

		return Permissions;

	}

	static void _PrintClient(clsUser User)
	{
		cout << "\t\t\t\t\t" << "User Card\n";
		cout << "\t\t\t\t\t" << "----------------------------\n";
		cout << "\t\t\t\t\t" << "First Name     : " << User.FirstName << '\n';
		cout << "\t\t\t\t\t" << "Last Name      : " << User.LastName << '\n';
		cout << "\t\t\t\t\t" << "Full Name      : " << User.FullName() << '\n';
		cout << "\t\t\t\t\t" << "Username       : " << User.UserName << '\n';
		cout << "\t\t\t\t\t" << "Email          : " << User.Email << '\n';
		cout << "\t\t\t\t\t" << "Phone          : " << User.Phone << '\n';
		cout << "\t\t\t\t\t" << "Password       : " << User.Password << '\n';
		cout << "\t\t\t\t\t" << "Permissions    : " << User.Permissions << '\n';
		cout << "\t\t\t\t\t" << "----------------------------\n";
	}

public:

	static void ShowAddClientScreen()
	{

		_DrawScreenHeader("   Add New User");
		cout << "\t\t\t\t\t" << "Enter UserName: ";
		string Username = clsInputValidate::ReadString();

		while (clsUser::IsUserExist(Username))
		{
			cout << "\t\t\t\t\t" << "Username Exist.\n" <<
				"\t\t\t\t\t" << "Enter different Username: ";
			Username = clsInputValidate::ReadString();
		}

		clsUser NewUser = clsUser::GetAddNewUserObject(Username);

		_ReadClientInfo(NewUser);

		clsUser::enSaveResults SaveResult = NewUser.Save();

		switch (SaveResult)
		{
		case clsUser::enSaveResults::svSucceeded:

			system("CLS");
			_DrawScreenHeader("   Add New Client");
			cout << "\n\t\t\t\t\t" << "Account Addeded Successfully\n\n";
			_PrintClient(NewUser);
			break;
		case clsUser::enSaveResults::svFailedEmptyObject:
			system("CLS");
			_DrawScreenHeader("   Add New Client");
			cout << "\n\t\t\t\t\t" << "Error account was not saved because it's Empty\n\n";
			break;
		}



	}

};
