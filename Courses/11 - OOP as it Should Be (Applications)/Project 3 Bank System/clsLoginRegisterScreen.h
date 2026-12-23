#pragma once
#include "clsScreen.h"
#include "clsUser.h"


class clsLoginRegisterScreen :protected clsScreen
{
private:

	static void _PrintLogRecordLine(clsUser::stLoginRecord Record)
	{
		cout << "\t\t\t" <<
			"| " << left << setw(23) << Record.Time <<
			"| " << left << setw(15) << Record.Username <<
			"| " << left << setw(10) << Record.Password <<
			"| " << left << setw(12) << Record.Permissions << "|\n";

	}

public:

	static void ShoweLoginRigsterScreen()
	{
		if (!CheckAccessRight(clsUser::pLoginRegister))
			return;

		
		vector <clsUser::stLoginRecord>  vRecord = clsUser::GetLoginRegisterList();

		string Title = "Login Register List Screen";
		string SubTitle = '(' + to_string(vRecord.size()) + ") Login(s).";

		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << "\t\t\t---------------------------------------------------------------------\n";

		if (vRecord.size() > 0)
		{
			cout << "\t\t\t" <<
				"| " << left << setw(23) << "Date/Time" <<
				"| " << left << setw(15) << "UserName" <<
				"| " << left << setw(10) << "Password" <<
				"| " << left << setw(12) << "Permission " << "|";
			cout << "\n\t\t\t---------------------------------------------------------------------\n";

			for (clsUser::stLoginRecord R : vRecord)
				_PrintLogRecordLine(R);

		}
		else
		{
			cout << "\t\t\t" <<
				"| " "\t\t\t\t\tNo Logins Available In the System!\t\t\t\t  " << "|\n";
		}
		cout << "\t\t\t---------------------------------------------------------------------\n";
	}
};

