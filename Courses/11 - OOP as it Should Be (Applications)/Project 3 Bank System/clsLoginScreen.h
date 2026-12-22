#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "Global.h"
#include "clsMainScreen.h"


class clsLoginScreen : protected clsScreen
{
	

private:

	static bool _Login()
	{
		
		bool LoginFailed = false;

		string Username = "",
			Password = "";

		short Counter = 3;

		do
		{
			if (LoginFailed)
			{
				Counter--;
				cout << "\n\t\t\t\t\t" << "Invalid Username/Password!\n\n";
				cout << "\t\t\t\t\t" << "You have " << Counter << " Trial(s) To login.\n\n";
				
			}

			cout << "\t\t\t\t\t" << "Enter Username: ";
			Username = clsInputValidate::ReadString();

			cout << "\t\t\t\t\t" << "Enter Password: ";
			Password = clsInputValidate::ReadString();

			CurrentUser = clsUser::Find(Username, Password);

			LoginFailed = CurrentUser.isEmpty();

		} while (LoginFailed && Counter >1);

		if (!LoginFailed)
		{
			CurrentUser.SaveLogFile();
			clsMainScreen::ShowMainMenu();
			return true;
		}
		else 
		{
			system("cls");
			_DrawScreenHeader(" Login Screen");
			cout << "\t\t\t\t\t" << "You are Locked after 3 Trials\n\n";
			
			return false;
		}
	}

public:

	

	static bool ShowLoginScreen()
	{
	
		system("cls");
		_DrawScreenHeader(" Login Screen");
		return _Login();
		
	}

};