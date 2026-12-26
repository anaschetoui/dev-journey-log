#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"


class clsTransferLogScreen: protected clsScreen
{
private :
	static void _PrintTransferLogLine(clsBankClient::stTransferRecord Record)
	{
		cout << "\t\t" <<
			"| " << left << setw(20) << Record.Date <<
			"| " << left << setw(10) << Record.SourceAccount<<
			"| " << left << setw(10) << Record.DestinationAccount <<
			"| " << left << setw(10) << Record.Amount <<
			"| " << left << setw(10) << Record.SourceBalance <<
			"| " << left << setw(10) << Record.DestinationBalance <<
			"| " << left << setw(10) << Record.Username << "|\n";

	}

public:

	static void ShowTransferLogScreen()
	{

		vector <clsBankClient::stTransferRecord> vRecord = clsBankClient::GetTransferLogList();

		string SubHeader = '(' + to_string(vRecord.size()) + ") Record(s).";

		_DrawScreenHeader("Transfer Log Screen", SubHeader);

		cout << "\t\t-----------------------------------------------------------------------------------------------\n";

		if (vRecord.size() > 0)
		{
			cout << "\t\t" <<
				"| " << left << setw(20) << "Date/Time" <<
				"| " << left << setw(10) << "S.Acc" <<
				"| " << left << setw(10) << "D.Acc" <<
				"| " << left << setw(10) << "Amount" <<
				"| " << left << setw(10) << "S.Blance" <<
				"| " << left << setw(10) << "D.Blance" <<
				"| " << left << setw(10) << "User " << "|";
			cout << "\n\t\t-----------------------------------------------------------------------------------------------\n";

			for (clsBankClient::stTransferRecord R : vRecord)
				_PrintTransferLogLine(R);

		}
		else
		{
			cout << "\t\t" <<
				"| " "\t\t\t\tNo Transfers Available In the System!\t\t\t\t  " << "|\n";
		}
		cout << "\t\t-----------------------------------------------------------------------------------------------\n";


	}

};

