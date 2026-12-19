#pragma once
#include <iostream>
#include <string>
#include <iomanip>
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
		
		
	}
};