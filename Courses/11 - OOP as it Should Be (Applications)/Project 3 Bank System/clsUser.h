#pragma once
#include <iostream>
#include "clsPerson.h"
#include "F://Documents/MyCodingJourney/Courses/10 - OOP as it Should Be (Concepts)/17 - Projects/P01 - String Library Project/clsString.h"
#include <fstream>
#include "F:/Documents/MyCodingJourney/Courses/10 - OOP as it Should Be (Concepts)/17 - Projects/P02 - Date Library Project/clsDate.h"
#include "F:/Documents/MyCodingJourney/Courses/11 - OOP as it Should Be (Applications)/Project 1 Utility Library/clsUtil.h"

class clsUser : public clsPerson
{
private:

	enum enMode
	{
		EmptyMode = 0,
		UpdateMode = 1,
		AddNewMode = 2
	};

	enMode _Mode = enMode::EmptyMode;

	string _UserName = "";
	string _Password = "";
	int _Permissions = 0;
	bool _MarkedForDalete = false;



	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static vector <clsUser> _LoadUsersDataFromFile()
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);

		vector <clsUser> vUsers;

		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToObject(Line);

				vUsers.push_back(User);
			}
			MyFile.close();
		}

		return vUsers;
	}

	static string _ConvertUserObjectToLine(clsUser User, string Seperator = "#//#")
	{

		return User.FirstName + Seperator + User.LastName + Seperator +
			User.Email + Seperator + User.Phone + Seperator +
			User.UserName + Seperator +
			clsUtil::EncryptText(User.Password,373) + Seperator + to_string(User.Permissions);
	}



	static clsUser _ConvertLineToObject(string Line, string Separator = "#//#")
	{
		vector <string> vUsers = clsString::vSplitString(Line, Separator);

		return clsUser(enMode::UpdateMode, vUsers[0], vUsers[1], vUsers[2], vUsers[3],
			vUsers[4], clsUtil::DecryptText(vUsers[5],373), stoi(vUsers[6]));
	}

	static void _SaveUsersDataToFile(vector <clsUser> vUSers)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out);

		if (MyFile.is_open())
		{
			for (clsUser& U : vUSers)
			{
				string Line = _ConvertUserObjectToLine(U);

				if (U._MarkedForDalete == false)
					MyFile << Line << endl;
			}

			MyFile.close();
		}
	}

	void _Update()
	{
		vector <clsUser> vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : vUsers)
			if (U.UserName == UserName)
			{
				U = *this;
				break;
			}


		_SaveUsersDataToFile(vUsers);

	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	void _AddDataLineToFile(string Line)
	{
		fstream MyFile;

		MyFile.open("Users.txt", ios::app);

		if (MyFile.is_open())
		{
			MyFile << Line << endl;

			MyFile.close();
		}
	}

	 string _ConvertToLogLine( string Seperator = "#//#")
	{
		

		return clsDate::GetSystemTime() + Seperator +
			UserName + Seperator +
			clsUtil::EncryptText(Password,373)+Seperator +
			to_string(Permissions);
	}

	 struct stLoginRecord;

	 static stLoginRecord _ConvertLogToRecord(string Line, string Separator = "#//#")
	 {
		 vector <string> vRecord = clsString::vSplitString(Line, Separator);

		 stLoginRecord vRecordLog;

		 vRecordLog.Time = vRecord[0];
		 vRecordLog.Username = vRecord[1];
		 vRecordLog.Password = clsUtil::DecryptText(vRecord[2],373);
		 vRecordLog.Permissions = stoi(vRecord[3]);

		 return vRecordLog;

	 }

public :

	enum enPermissions
	{
		pAll = -1, pShowClients = 1, pAddClient = 2, pDeleteClient = 4,
		pUpdateClient = 8, pFindClient = 16, pTransactions = 32,
		pManageUsers = 64, pLoginRegister = 128
	};

	clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName, string Password, int Permission) 
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permission;

	}

	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}


	string GetUserName()
	{
		return _UserName;
	}


	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;


	void SetPassword(string Password)
	{
		_Password = Password;
	}

	string GetPassword()
	{
		return _Password;
	}

	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	void SetPermissions(int Permissions)
	{
		_Permissions = Permissions;
	}


	int GetPermissions()
	{
		return _Permissions;
	}


	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

	bool isEmpty()
	{
		return _Mode == enMode::EmptyMode;
	}

	

	static clsUser Find(string UserName)
	{
		fstream MyFile;

		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToObject(Line);

				if (User.UserName == UserName)
				{
					MyFile.close();
					return User;
				}
			}
			MyFile.close();
		}

		return _GetEmptyUserObject();
	}

	static clsUser Find(string UserName, string Password)
	{
		fstream MyFile;

		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line = "";

			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToObject(Line);

				if (User._UserName == UserName && User._Password == Password)
				{
					MyFile.close();
					return User;
				}

			}
			MyFile.close();

		}

		return _GetEmptyUserObject();
	}

	static bool IsUserExist(string UserName)
	{
		clsUser User = clsUser::Find(UserName);

		return (!User.isEmpty());
	}


	enum enSaveResults
	{
		svFailedEmptyObject = 0,
		svSucceeded = 1,
		svFailedUserNameExists = 3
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
			if (IsUserExist(_UserName))
				return enSaveResults::svFailedUserNameExists;
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}
			break;
		}
		return enSaveResults::svFailedEmptyObject;
	}

	static vector <clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	static clsUser GetAddNewUserObject(string UserName)
	{
		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}


	bool Delete()
	{
		vector <clsUser> vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : vUsers)
		{
			if (_UserName == U.UserName)
			{
				U._MarkedForDalete = true;
				break;
			}
		}

		_SaveUsersDataToFile(vUsers);

		*this = _GetEmptyUserObject();

		return true;

	}

	bool CheckAccessPermission(enPermissions Permission)
	{
		if (this->Permissions == enPermissions::pAll)
			return true;

		if ((this->Permissions & Permission) == Permission)
			return true;

		else
			return false;

	}

	 void SaveLogFile()
	{
		fstream MyFile;

		MyFile.open("LoginRegister.txt", ios::app);

		if (MyFile.is_open())
		{
			string Line = _ConvertToLogLine();

			MyFile << Line << endl;
			
			MyFile.close();
		}
	}

	 struct stLoginRecord
	 {
		 string Time = "",
			 Username = "",
			 Password = "";
		 int Permissions = 0;
	 };


	 static vector <stLoginRecord> GetLoginRegisterList()
	 {
		 vector <stLoginRecord> vRecord;

		 fstream MyFile;

		 MyFile.open("LoginRegister.txt", ios::in);

		 if (MyFile.is_open())
		 {
			 string Line;

			 while (getline(MyFile, Line))
				 vRecord.push_back(_ConvertLogToRecord(Line));

			 MyFile.close();
		 }

		 return vRecord;
	 }



};

