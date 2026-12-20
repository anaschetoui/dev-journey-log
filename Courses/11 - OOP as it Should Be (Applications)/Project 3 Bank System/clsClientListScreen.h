#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include <iomanip>

class clsClientListScreen : protected clsScreen
{
private :

	static void _PrintClientRecordLine(clsBankClient Client)
	{
		cout << "\t" << 
			"| " <<left<<setw(15) << Client.AccountNumber <<
			"| " <<left<<setw(20) << Client.FullName() <<
			"| " <<left<<setw(12) << Client.Phone <<
			"| " <<left<<setw(25) << Client.Email <<
			"| " <<left<<setw(10) << Client.PINCode <<
			"| " <<left<<setw(12) << Client.Balance << "|\n";

	}

public:

	static void ShowClientsList()
	{
		if (!CheckAccessRight(clsUser::pShowClients))
			return;

		vector <clsBankClient> vClients = clsBankClient::GetClientList();

		string Title = "Client List Screen";
		string SubTitle = '(' + to_string(vClients.size()) + ") Client(s).";

		clsScreen::_DrawScreenHeader(Title , SubTitle);

		cout << "\t-----------------------------------------------------------------------------------------------------------\n";

		if(vClients.size()>0) 
		{
			cout << "\t" <<
				"| " << left << setw(15) << "Account Number" <<
				"| " << left << setw(20) << "Client Name" <<
				"| " << left << setw(12) << "Phone" <<
				"| " << left << setw(25) << "Email" <<
				"| " << left << setw(10) << "PIN Code" <<
				"| " << left << setw(12) << "Balance " << "|";
			cout << "\n\t-----------------------------------------------------------------------------------------------------------\n";

			for (clsBankClient C : vClients)
				_PrintClientRecordLine(C);
			
		}
		else
		{
			cout << "\t" <<
				"| " "\t\t\t\t\tNo Clients Available In the System!\t\t\t\t  " << "|\n";
		}
		cout << "\t-----------------------------------------------------------------------------------------------------------\n";
	}
};

