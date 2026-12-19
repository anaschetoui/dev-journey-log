#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "Global.h"
#include "clsMainScreen.h"


class clsLoginScreen : protected clsScreen
{
private:

	static void _Login()
	{
		bool LoginFailed = false;

		string Username = "",
			   Password = "";

		do
		{
			if (LoginFailed)
				cout << "\t\t\t\t\t" << "Invalid Username/Password!\n\n";
			
			cout << "\t\t\t\t\t" << "Enter Username: ";
			Username = clsInputValidate::ReadString();

			cout << "\t\t\t\t\t" << "Enter Password: ";
			Password = clsInputValidate::ReadString();

			CurrentUser = clsUser::Find(Username, Password);

			LoginFailed = CurrentUser.isEmpty();

			
		} while (LoginFailed);

		clsMainScreen::ShowMainMenu();
	}

public:

	static void ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader(" Login Screen");
		_Login();
	}

};