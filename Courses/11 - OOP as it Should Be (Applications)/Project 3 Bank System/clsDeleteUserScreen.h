#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "F://Documents/MyCodingJourney/Courses/11 - OOP as it Should Be (Applications)/Project 2 Input and Validation Library/clsInputValidate.h"

class clsDeleteUserScreen : protected clsScreen
{
private:

	static void _PrintUser(clsUser User)
	{
		cout << "\n\n";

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

	static void ShowDeleteUserScreen()
	{
		_DrawScreenHeader("\t Delete User");

		cout << "\t\t\t\t\t" << "Enter Username: ";
		string Username = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(Username))
		{
			cout << "\t\t\t\t\t" << "The Username not Exist: \n";
			cout << "\t\t\t\t\t" << "Enter Username: ";
			Username = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(Username);

		_PrintUser(User);

		char Answer = 'N';

		cout << "\t\t\t\t" << "Are you sure do you want to delete this User (Y/N): ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			if (User.Delete())
				cout << "\t\t\t\t\t" << "User Deleted Successfully.\n";

			else
				cout << "\t\t\t\t\t" << "Error, User Not Deleted!\n";
		}


	}


};

