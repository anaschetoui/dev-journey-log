#include <iostream>
#include "clsUser.h"


int main()
{
	clsUser User = User.Find("Admin");

	cout <<   "Fist Name  : " << User.FirstName;
	cout << "\nLast Name  : " << User.LastName;
	cout << "\nFull Name  : " << User.FullName();
	cout << "\nUsernmame  : " << User.UserName;
	cout << "\nPassword   : " << User.Password;
	cout << "\nEmail      : " << User.Email;
	cout << "\nPhone      : " << User.Phone;
	cout << "\nPermission : " << User.Permissions << "\n\n";
		 
	return 0;
}