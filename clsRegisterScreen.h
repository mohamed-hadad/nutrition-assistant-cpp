#pragma once
#include <iostream>
#include <string>
#include "clsUser.h"
#include "clsFitnessProfile.h"
#include "clsInputValidator.h"
#include "clsProfileReader.h"
#include "clsConsoleUI.h"

using std::cout;
using std::string;

class clsRegisterScreen
{
	static void _ReadNewUser(clsUser& NewUser)
	{
		string Username = "";                      clsProfileReader::ReadUsername(Username);
		string Password = "";                      clsProfileReader::ReadPassword(Password);
		string FirstName = "", LastName = "";      clsProfileReader::ReadName(FirstName, LastName);
		float Age = 0;                             clsProfileReader::ReadAge(Age);
		float Weight = 0;                          clsProfileReader::ReadWeight(Weight);
		float Height = 0;                          clsProfileReader::ReadHeight(Height);
		clsFitnessProfile::enGender Gender;        clsProfileReader::ReadGender(Gender);

		float Bodyfat = 0;
		clsFitnessProfile::enBodyfatLevel BodyfatLevel = clsFitnessProfile::eNone;
		clsProfileReader::ReadBodyfat(Bodyfat, BodyfatLevel, Gender == clsFitnessProfile::eMale);

		clsFitnessProfile::enActivityLevel ActivityLevel; clsProfileReader::ReadActivityLevel(ActivityLevel);
		clsFitnessProfile::enGoal Goal;                   clsProfileReader::ReadGoal(Goal);

		NewUser = clsUser(Username, Password, FirstName, LastName, Age, Weight, Height, Bodyfat, BodyfatLevel, Gender, ActivityLevel, Goal);
	}

public:
	static void ShowRegisterScreen()
	{
		clsConsoleUI::ClearScreen();
		cout << clsConsoleUI::Paint("\n\n\n\t\t\t\t━━━━━━━━━━━━━━━━ ◆   R E G I S T E R   ◆ ━━━━━━━━━━━━━━━━", clsConsoleUI::Bold());
		cout << clsConsoleUI::Paint("\n\n\t\t\t\t\t     SET UP YOUR FITNESS PROFILE\n\n\n", clsConsoleUI::Bold());

		clsUser NewUser;
		_ReadNewUser(NewUser);

		if (NewUser.Save())
			cout << clsConsoleUI::Paint("\n\n\t\t\t\tAccount created successfully!", clsConsoleUI::Bold() + clsConsoleUI::Green());
		else
			cout << clsConsoleUI::Paint("\n\n\t\t\t\tCould not create the account. Please try again.", clsConsoleUI::Red());

		cout << "\n\n\t\t\t\tPress [Enter] to continue to login...";
		clsConsoleUI::Pause();
	}
};