#pragma once
#include <iostream>
#include <string>
#include "clsLoginScreen.h"
#include "clsRegisterScreen.h"
#include "clsInputValidator.h"
#include "clsConsoleUI.h"

using std::cout;
using std::string;

class clsWelcomeScreen
{
	enum enWelcomeScreenOption { eLogin = 1, eRegister = 2, eExit = 3 };
	static bool _ImplementWelcomeScreenOption(enWelcomeScreenOption Option)
	{
		switch (Option)
		{
		case enWelcomeScreenOption::eLogin:
			return clsLoginScreen::ShowLoginScreen();
		case enWelcomeScreenOption::eRegister:
			clsRegisterScreen::ShowRegisterScreen();
			return clsLoginScreen::ShowLoginScreen();
		case enWelcomeScreenOption::eExit:
			return false;
		default:
			return false;
		}
	}


	inline static const string Banner =
		R"(


			  ███╗   ██╗██╗   ██╗████████╗██████╗ ██╗████████╗██╗ ██████╗ ███╗   ██╗
			  ████╗  ██║██║   ██║╚══██╔══╝██╔══██╗██║╚══██╔══╝██║██╔═══██╗████╗  ██║
			  ██╔██╗ ██║██║   ██║   ██║   ██████╔╝██║   ██║   ██║██║   ██║██╔██╗ ██║
			  ██║╚██╗██║██║   ██║   ██║   ██╔══██╗██║   ██║   ██║██║   ██║██║╚██╗██║
			  ██║ ╚████║╚██████╔╝   ██║   ██║  ██║██║   ██║   ██║╚██████╔╝██║ ╚████║
			  ╚═╝  ╚═══╝ ╚═════╝    ╚═╝   ╚═╝  ╚═╝╚═╝   ╚═╝   ╚═╝ ╚═════╝ ╚═╝  ╚═══╝

					        A  S  S  I  S  T  A  N  T


		)";

	inline static const string WelcomeLine = R"(
				━━━━━━━━━━━━━━━━━ ◆   W E L C O M E   ◆ ━━━━━━━━━━━━━━━━━
		)";
	inline static const string ChoicesLine = R"(
				[1] Login
				[2] Create New Account
				[3] Exit
		)";
	inline static const string Line = R"(
				━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━)";

	static void _PrintWelcomeMenu()
	{
		cout << clsConsoleUI::Paint(Banner, clsConsoleUI::Bold() + clsConsoleUI::Cyan());
		cout << clsConsoleUI::Paint(WelcomeLine, clsConsoleUI::Bold());
		cout << ChoicesLine;
		cout << clsConsoleUI::Paint(Line, clsConsoleUI::Bold());

	}
public:
	static void ShowWelcomeScreen()
	{
		int Answer = 0;
		bool KeepRunning = true;
		do {
			clsConsoleUI::ClearScreen();
			_PrintWelcomeMenu();
			cout << "\n\t\t\t\tSelect an option [1-3]: ";
			while (!clsInputValidator::TryReadNumBetween(1, 3, Answer))
			{
				clsConsoleUI::ClearScreen();
				_PrintWelcomeMenu();
				cout << clsConsoleUI::Paint("\n\t\t\t\tInvalid choice.", clsConsoleUI::Red());
				cout << "\n\t\t\t\tSelect an option [1-3]: ";
			}
			KeepRunning = enWelcomeScreenOption(Answer) != enWelcomeScreenOption::eExit && _ImplementWelcomeScreenOption(enWelcomeScreenOption(Answer));
		} while (KeepRunning);
		clsConsoleUI::ClearScreen();
	}
};

