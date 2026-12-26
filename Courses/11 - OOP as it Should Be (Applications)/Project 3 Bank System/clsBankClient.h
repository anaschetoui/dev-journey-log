#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "F:\Documents\MyCodingJourney\Courses\11 - OOP as it Should Be (Applications)\Project 2 Input and Validation Library\clsInputValidate.h"
#include "F:\Documents\MyCodingJourney\Courses\10 - OOP as it Should Be (Concepts)\17 - Projects\P02 - Date Library Project\clsDate.h"


class clsBankClient : public clsPerson
{
private:

	string _AccountNumber = "";
	string _PINCode = "";
	double _Balance = 0;
	bool _MarkedForDalete = false;

	enum enMode
	{
		EmptyMode = 0,
		UpdateMode = 1,
		AddNewMode = 2
	};

	enMode _Mode;

	static clsBankClient _ConvertLineToObject(string Line, string Separator = "#//#")
	{
		vector <string> Client = clsString::vSplitString(Line, Separator);

		return clsBankClient(enMode::UpdateMode, Client[0], Client[1], Client[2], Client[3],
			Client[4], Client[5], stod(Client[6]));
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static vector <clsBankClient> _LoadClientsDataFromFile()
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		vector <clsBankClient> vClients;

		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToObject(Line);
		
				vClients.push_back(Client);
			}
			MyFile.close();
		}

		return vClients;
	}

	static string _ConvertClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
	{

		return Client.FirstName + Seperator + Client.LastName + Seperator +
			Client.Email + Seperator + Client.Phone + Seperator +
			Client.AccountNumber + Seperator +
			Client.PINCode + Seperator + to_string(Client.Balance);
	}


	static void _SaveClientsDataToFile(vector <clsBankClient> vClients)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);

		if (MyFile.is_open())
		{
			for (clsBankClient& C : vClients)
			{
				string Line = _ConvertClientObjectToLine(C);

				if(C._MarkedForDalete==false)
				MyFile << Line << endl;
			}

			MyFile.close();
		}
	}

	void _Update()
	{
		vector <clsBankClient> vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : vClients)
			if (C.AccountNumber == AccountNumber)
			{
				C = *this;
				break;
			}


		_SaveClientsDataToFile(vClients);

	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}

	void _AddDataLineToFile(string Line)
	{
		fstream MyFile;

		MyFile.open("Clients.txt", ios::app);

		if (MyFile.is_open())
		{
			MyFile << Line << endl;

			MyFile.close();
		}
	}

	string _PrepareTransferLogRecord(clsBankClient DestinationAccount,double Amount, string Usename,string Seperator = "#//#")
	{
		
		return clsDate::GetSystemTime() + Seperator +
			AccountNumber + Seperator +
			DestinationAccount.AccountNumber + Seperator +
			to_string(Amount) + Seperator +
			to_string(Balance) + Seperator +
			to_string(DestinationAccount.Balance) + Seperator +
			Usename;
			
	}

	void _RegisterTransactionsLog(clsBankClient DestinationAccount, double Amount, string Username)
	{
		fstream MyFile;

		MyFile.open("TransactionsLog.txt", ios::app);

		if (MyFile.is_open())
		{
			string Line = _PrepareTransferLogRecord(DestinationAccount, Amount, Username);

			MyFile << Line << endl;

			MyFile.close();
		}
	}
	struct stTransferRecord;
	static struct stTransferRecord _ConvertTransferLogLineToRecord(string Line)
	{
		vector <string> vRecord = clsString::vSplitString(Line, "#//#");
		
		stTransferRecord stRecord;
		stRecord.Date = vRecord[0];
		stRecord.SourceAccount = vRecord[1];
		stRecord.DestinationAccount = vRecord[2];
		stRecord.Amount = stod(vRecord[3]);
		stRecord.SourceBalance = stod(vRecord[4]);
		stRecord.DestinationBalance = stod(vRecord[5]);
		stRecord.Username = vRecord[6];
		
		return stRecord;

	
	}

public:

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
		string AccountNumber, string PINCode, double Balance) :
		clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_Balance = Balance;
		_PINCode = PINCode;

	}

	string GetAccountNumber()
	{
		return _AccountNumber;
	}

	__declspec(property(get = GetAccountNumber)) string AccountNumber;

	void SetBalance(double Balance)
	{
		_Balance = Balance;

	}

	double GetBalance()
	{
		return _Balance;
	}

	__declspec(property(get = GetBalance, put = SetBalance))  double Balance;


	void SetPINCode(string PINCode)
	{
		_PINCode = PINCode;
	}

	string GetPINCode()
	{
		return _PINCode;
	}

	__declspec(property(get = GetPINCode, put = SetPINCode)) string PINCode;

	bool IsEmpty()
	{
		return _Mode == enMode::EmptyMode;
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
				clsBankClient Client = _ConvertLineToObject(Line);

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
		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line = "";

			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToObject(Line);

				if (Client.AccountNumber == AccountNumber && Client._PINCode == PINCode)
				{
					MyFile.close();
					return Client;
				}

			}
			MyFile.close();

		}

		return _GetEmptyClientObject();
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = clsBankClient::Find(AccountNumber);

		return (!Client.IsEmpty());
	}


	enum enSaveResults
	{
		svFailedEmptyObject = 0,
		svSucceeded = 1,
		svFailedAccountNumberExists = 3
	};


	enSaveResults Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
			return enSaveResults::svFailedEmptyObject;
			break;
		case enMode::UpdateMode:
			_Update();
			return enSaveResults::svSucceeded;
			break;

		case enMode::AddNewMode:
			if (IsClientExist(AccountNumber))
				return enSaveResults::svFailedAccountNumberExists;
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}

			break;
		}
	}

	static vector <clsBankClient> GetClientList()
	{
		return _LoadClientsDataFromFile();
	}

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}


	bool Delete()
	{
		vector <clsBankClient> vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : vClients)
		{
			if (_AccountNumber == C.AccountNumber)
			{
				C._MarkedForDalete = true;
				break;
			}
		}

		_SaveClientsDataToFile(vClients);

		*this = _GetEmptyClientObject();

		return true;

	}

	void Deposit(double Amount)
	{
		_Balance += Amount;
		Save();
	}

	bool Withraw(double Amount)
	{
		if (Amount > _Balance)
			return false;
		else
		{
			_Balance -= Amount;
			Save();
			return true;
		}
	}

	static double TotalBalances()
	{
		vector <clsBankClient> vClients = _LoadClientsDataFromFile();
		double Total = 0;

		for (clsBankClient Client : vClients)
			Total += Client.Balance;
		
		return Total;
	}

	bool Transfer(double Amount, clsBankClient &DestinationAccount, string Username)
	{
		if (Amount > Balance)
			return false;

		Withraw(Amount);
		DestinationAccount.Deposit(Amount);
		_RegisterTransactionsLog(DestinationAccount, Amount, Username);
		return true;
	}


	struct stTransferRecord
	{
		string Date,
			SourceAccount,
			DestinationAccount,
			Username;
		double Amount,
			SourceBalance,
			DestinationBalance;
	};

	static vector <stTransferRecord> GetTransferLogList()
	{
		vector <stTransferRecord>  vRecord;
		
		fstream MyFile("TransactionsLog.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
				vRecord.push_back(_ConvertTransferLogLineToRecord(Line));
			
			MyFile.close();
		}

		return vRecord;
	}
	
};