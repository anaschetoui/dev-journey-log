#pragma once
#include <iostream>
#include <string>
using namespace std;


class clsInterfaceCommunication
{

public:

	virtual void SendEmail(string Tile, string Body) = 0;
	virtual void SendSMS(string Title, string Message) = 0;
	virtual void SendFax(string Title, string Body) = 0;
};

