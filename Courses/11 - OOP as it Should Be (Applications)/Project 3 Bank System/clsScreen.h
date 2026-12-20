#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "Global.h"
#include "F:/Documents/MyCodingJourney/Courses/10 - OOP as it Should Be (Concepts)/17 - Projects/P02 - Date Library Project/clsDate.h"
using namespace std;


class clsScreen
{
protected:

	static void _DrawScreenHeader(string Title, string SubTitle="")
	{
		cout << setw(37) << left << "" << "______________________________________\n\n";
		cout << setw(37) << left << "" << "\t       " << Title << endl;
		if (SubTitle != "")
			cout << setw(37) << left << "" << "\t        " << SubTitle << endl;
		cout << setw(37) << left << "" << "______________________________________\n\n";
		cout << setw(39) << left << "" << "User: " << CurrentUser.UserName <<'\n';
		clsDate Date;
		cout << setw(39) << left << "" << "Date: " << clsDate::FormatDate(Date) << "\n\n";
		
		
	}

	static bool CheckAccessRight(clsUser::enPermissions Permission)
	{
		if (!CurrentUser.CheckAccessPermission(Permission))
		{
			_DrawScreenHeader("   Access Denied!","Contact your Admin.");
			return false;
		}
		else
			return true;
	}
};