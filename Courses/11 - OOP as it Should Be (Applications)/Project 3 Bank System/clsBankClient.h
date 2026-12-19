#pragma once
#include <iostream>
#include "clsPerson.h"
#include <vector>
#include <fstream>
#include "F:/Documents/MyCodingJourney/Courses/10 - OOP as it Should Be (Concepts)/17 - Projects/P01 - String Library Project/clsString.h"
using namespace std;

class clsBankClient : public clsPerson
{
private:

	string _AccountNumber = "";
	string _PINCode = "";
	double _Balance = 0;

	enum enMode
	{
		EmptyMode = 0,
		UpdateMode = 1
	};

	enMode _Mode = enMode::EmptyMode;


	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static clsBankClient _LoadClientsDataFromFile(string Line)
	{
		vector <string> vClients = clsString::vSplitString(Line, "#//#");


		return clsBankClient(enMode::UpdateMode, vClients[0], vClients[1], vClients[2], vClients[3],
			vClients[4], vClients[5], stod(vClients[6]));
	}

	string _ConverClientObjectToLine(clsBankClient Client, string Seperator)
	{
		return Client.FirstName + Seperator +
			Client.LastName + Seperator +
			Client.Email + Seperator +
			Client.Phone + Seperator +
			Client.AccountNumber + Seperator +
			Client.PINCode + Seperator +
			to_string(Client.Balance);
	}

	void _SaveClientsDataToFile()
	{
		fstream MyFile;

		MyFile.open("Clients.txt", ios::out);

		if (MyFile.is_open())
		{

		}
	}

public:

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
		string AccountNumber, string PINCode, double Balance) :
		clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PINCode = PINCode;
		_Balance = Balance;
	}

	string GetAccountNumber()
	{
		return _AccountNumber;
	}

	__declspec(property(get = GetAccountNumber)) string AccountNumber;

	void SetPINCode(string PINCode)
	{
		_PINCode = PINCode;
	}

	string GetPINCode()
	{
		return _PINCode;
	}

	__declspec(property(get = GetPINCode, put = SetPINCode)) string PINCode;

	void SetBalance(double Balance)
	{
		_Balance = Balance;
	}

	double GetBalance()
	{
		return _Balance;
	}

	__declspec(property(get = GetBalance, put = SetBalance)) double Balance;


	bool isEmpty()
	{
		return _Mode == enMode::EmptyMode;
	}

	void Print()
	{
		cout << "\tClient Card\n";
		cout << "----------------------------\n";
		cout << "First Name : " << FirstName << '\n';
		cout << "Last Name  : " << LastName << '\n';
		cout << "Full Name  : " << FullName() << '\n';
		cout << "Acc. Number: " << AccountNumber << '\n';
		cout << "Email      : " << Email << '\n';
		cout << "Phone      : " << Phone << '\n';
		cout << "PIN Code   : " << PINCode << '\n';
		cout << "Balance    : " << Balance << '\n';
		cout << "----------------------------\n";
	}

	static clsBankClient Find(string AccountNumber)
	{
		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _LoadClientsDataFromFile(Line);
				if (Client.AccountNumber == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
			}

			MyFile.close();
		}

		return _GetEmptyClientObject();

	}

	static clsBankClient Find(string AccountNumber, string PINCode)
	{
		clsBankClient Client = Find(AccountNumber);

		if (!Client.isEmpty())
		{
			if (Client.PINCode == PINCode)
				return Client;
		}

		return _GetEmptyClientObject();
	}


	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = clsBankClient::Find(AccountNumber);

		return (!Client.isEmpty());
	}

	enum enSaveResults
	{
		svFaildEmptyObject = 0,
		svSucceeded = 1
	};

	static vector <clsBankClient> GetClientList()
	{
		fstream MyFile;
		vector <clsBankClient> vClients;

		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _LoadClientsDataFromFile(Line);

				vClients.push_back(Client);

			}

			MyFile.close();

			
		}

		return vClients;
	}
};