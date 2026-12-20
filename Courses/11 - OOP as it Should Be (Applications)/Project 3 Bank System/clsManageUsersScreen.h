#pragma once
#include "clsScreen.h"
#include "F:\Documents\MyCodingJourney\Courses\11 - OOP as it Should Be (Applications)\Project 2 Input and Validation Library\clsInputValidate.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

class clsManageUsersScreen: protected clsScreen
{
private:

	enum enManageUsersMenu
	{
		eList = 1,
		eAdd = 2,
		eDelete = 3,
		eUpdate = 4,
		eFind = 5,
		eMainMenu = 6

	};

	static void _GoBackToManageUsersMenu()
	{
		cout << "\n" << setw(30) << "" << "Press Any Button to Go Back to Manage Users Menu....";
		system("pause > 0");
		ShowManageUsersMenuScreen();
	}

	static void _PerformManageUsersMenu(enManageUsersMenu Option)
	{

		switch (Option)
		{
		case enManageUsersMenu::eList:
			system("CLS");
			clsListUsersScreen::ShowUsersList();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersMenu::eAdd:
			system("CLS");
			clsAddNewUserScreen::ShowAddClientScreen();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersMenu::eDelete:
			system("CLS");
			clsDeleteUserScreen::ShowDeleteUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersMenu::eUpdate:
			system("cls");
			clsUpdateUserScreen::ShowUpdateUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersMenu::eFind:
			system("cls");
			clsFindUserScreen::ShowFindUserScreen();
			_GoBackToManageUsersMenu();
			break;
		case enManageUsersMenu::eMainMenu:
			break;

		}

	}

public:

	static void ShowManageUsersMenuScreen()
	{
		if (!CheckAccessRight(clsUser::pManageUsers))
			return;

		system("CLS");
		_DrawScreenHeader("\Manage Users Screen");
	
		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(32) << left << "" << "\t\Manage Users Menu\n";
		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(37) << left << "" << "[1] List Users.\n";
		cout << setw(37) << left << "" << "[2] Add New User.\n";
		cout << setw(37) << left << "" << "[3] Delete User.\n";
		cout << setw(37) << left << "" << "[4] Update User.\n";
		cout << setw(37) << left << "" << "[5] Find User.\n";
		cout << setw(37) << left << "" << "[6] Main Menu.\n";
		cout << setw(32) << left << "" << "================================================\n";
		cout << setw(32) << left << "" << "Choose what do you want to do [1 to 6]: ";

		_PerformManageUsersMenu((enManageUsersMenu)clsInputValidate::ReadShortNumberBetween(1, 6));
	}

};

