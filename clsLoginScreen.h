#pragma once
#include <iostream>
#include <string>
#include "clsUser.h"
#include "clsInputValidator.h"
#include "clsConsoleUI.h"
#include "clsMainMenuScreen.h"

using std::cout;
using std::string;

class clsLoginScreen
{
public:
	static bool ShowLoginScreen()
	{
		short attempts = 3;
		bool LoginFailed = false;
		string Username = "";
		string Password = "";
		do {
			clsConsoleUI::ClearScreen();
			cout << clsConsoleUI::Paint("\n\n\n\t\t\t\t━━━━━━━━━━━━━━━━━━━ ◆   L O G I N   ◆ ━━━━━━━━━━━━━━━━━━━", clsConsoleUI::Bold());

			if (LoginFailed)
			{
				cout << clsConsoleUI::Paint("\n\n\t\t\t\t Incorrect username or password.", clsConsoleUI::Red());
				cout << clsConsoleUI::Paint("\n\t\t\t\t You have " + std::to_string(attempts) + " more tries.", clsConsoleUI::Red());
			}

			cout << "\n\n\t\t\t\t Enter username: ";
			Username = clsInputValidator::ReadString();
			cout << "\n\t\t\t\t Enter password: ";
			Password = clsInputValidator::ReadString();

			LoginFailed = !clsUser::IsValidCredentials(Username, Password);

			if (LoginFailed)
				attempts--;

			if (attempts == 0)
			{
				cout << clsConsoleUI::Paint("\n\n\t\t\t\t Too many failed attempts.", clsConsoleUI::Red());
				cout << clsConsoleUI::Paint("\n\t\t\t\t Press [Enter] to return to welcome menu...", clsConsoleUI::Gray());
				clsConsoleUI::Pause();
				return true;
			}

		} while (LoginFailed);

		clsUser* User = clsUser::FindUserByUsername(Username);
		if (User == nullptr)
			return true;

		return clsMainMenuScreen::ShowMainMenuScreen(*User);
	}
};