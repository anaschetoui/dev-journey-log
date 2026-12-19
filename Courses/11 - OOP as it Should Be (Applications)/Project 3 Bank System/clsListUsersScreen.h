#pragma once
#include "clsUser.h"
#include "clsScreen.h"



class clsListUsersScreen : protected clsScreen
{
private:

	static void _PrintUserRecordLine(clsUser User)
	{
		cout << "\t" <<
			"| " << left << setw(15) << User.UserName <<
			"| " << left << setw(20) << User.FullName() <<
			"| " << left << setw(12) << User.Phone <<
			"| " << left << setw(25) << User.Email <<
			"| " << left << setw(10) << User.Password <<
			"| " << left << setw(12) << User.Permissions << "|\n";

	}

public:
	
	static void ShowUsersList()
	{
		vector <clsUser> vUsers = clsUser::GetUsersList();

		string Title = "Users List Screen";
		string SubTitle = '(' + to_string(vUsers.size()) + ") User(s).";

		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << "\t-----------------------------------------------------------------------------------------------------------\n";

		if (vUsers.size() > 0)
		{
			cout << "\t" <<
				"| " << left << setw(15) << "UserName" <<
				"| " << left << setw(20) << "Full Name" <<
				"| " << left << setw(12) << "Phone" <<
				"| " << left << setw(25) << "Email" <<
				"| " << left << setw(10) << "Password" <<
				"| " << left << setw(12) << "Permission " << "|";
			cout << "\n\t-----------------------------------------------------------------------------------------------------------\n";

			for (clsUser U : vUsers)
				_PrintUserRecordLine(U);

		}
		else
		{
			cout << "\t" <<
				"| " "\t\t\t\t\tNo Users Available In the System!\t\t\t\t  " << "|\n";
		}
		cout << "\t-----------------------------------------------------------------------------------------------------------\n";
	}

};

