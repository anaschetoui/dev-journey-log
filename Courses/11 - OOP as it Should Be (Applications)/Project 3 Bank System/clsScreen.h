#pragma once
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;


class clsScreen
{
protected:

	static void _DrawScreenHeader(string Title)
	{
		cout << setw(37) << left << "" << "______________________________________\n\n";
		cout << setw(37) << left << "" << "\t\t    " << Title << endl;
		cout << setw(37) << left << "" << "______________________________________\n\n";
	}
};