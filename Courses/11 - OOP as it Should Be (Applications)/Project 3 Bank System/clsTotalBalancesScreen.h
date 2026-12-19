#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "F://Documents/MyCodingJourney/Courses/11 - OOP as it Should Be (Applications)/Project 1 Utility Library/clsUtil.h"


class clsTotalBalancesScreen : protected clsScreen
{

private:

	static void _PrintClientRecordLine(clsBankClient Client)
	{
		cout << "\t\t\t\t" <<
			"| " << left << setw(15) << Client.AccountNumber <<
			"| " << left << setw(20) << Client.FullName() <<
			"| " << left << setw(12) << Client.Balance << "|\n";

	}

public:

	static void ShowTotalBalances()
	{
		vector <clsBankClient> vClients = clsBankClient::GetClientList();

		string Title = "Client List Screen";
		string SubTitle = '(' + to_string(vClients.size()) + ") Client(s).";

		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << "\t\t\t\t------------------------------------------------------\n";

		double TotalBalances = clsBankClient::TotalBalances();

		if (vClients.size() > 0)
		{
			cout << "\t\t\t\t" <<
				"| " << left << setw(15) << "Account Number" <<
				"| " << left << setw(20) << "Client Name" <<
				"| " << left << setw(12) << "Balance " << "|";
			cout << "\n\t\t\t\t------------------------------------------------------\n";

			for (clsBankClient C : vClients)
				_PrintClientRecordLine(C);
			cout << "\t\t\t\t------------------------------------------------------\n";

			cout <<'\n'<< clsUtil::Tabs(7) << "Total Balances = " << TotalBalances << endl;
			cout << clsUtil::Tabs(3) << clsUtil::NumberToText(TotalBalances)<<endl;

			

		}
		else
		{
			cout << "\t\t\t\t" <<
				"| " "      No Clients Available In the System!\t     " << "|\n";
			cout << "\t\t\t\t------------------------------------------------------\n";
		}
		
	}

};

