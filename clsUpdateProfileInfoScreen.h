#pragma once
#include <iostream>
#include <string>
#include "clsUser.h"
#include "clsInputValidator.h"
#include "clsProfileReader.h"
#include "clsConsoleUI.h"

using std::cout;
using std::string;

class clsUpdateProfileInfoScreen
{
	enum enUpdateOptions { eName = 1, eAge, eWeight, eHeight, eGender, eBodyfat, eActivityLevel, eGoal, eAll, eNone };

	static void _ImplementUpdateOption(enUpdateOptions Ans, clsFitnessProfile& Profile)
	{
		if (Ans == eName)
		{
			string FirstName = "", LastName = "";
			clsProfileReader::ReadName(FirstName, LastName);
			Profile.SetName(FirstName, LastName);
		}
		else if (Ans == eAge)
		{
			float Age = 0;
			clsProfileReader::ReadAge(Age);
			Profile.SetAge(Age);
		}
		else if (Ans == eWeight)
		{
			float Weight = 0;
			clsProfileReader::ReadWeight(Weight);
			Profile.SetWeight(Weight);
		}
		else if (Ans == eHeight)
		{
			float Height = 0;
			clsProfileReader::ReadHeight(Height);
			Profile.SetHeight(Height);
		}
		else if (Ans == eBodyfat)
		{
			float Bodyfat = 0;
			clsFitnessProfile::enBodyfatLevel BodyfatLevel = clsFitnessProfile::eNone;
			clsProfileReader::ReadBodyfat(Bodyfat, BodyfatLevel, Profile.IsMale());

			if (Bodyfat > 0)
				Profile.SetBodyfat(Bodyfat);
			else
				Profile.ClearBodyfat();

			Profile.SetBodyfatLevel(BodyfatLevel);
		}
		else if (Ans == eGender)
		{
			clsFitnessProfile::enGender Gender;
			clsProfileReader::ReadGender(Gender);
			Profile.SetGender(Gender);
		}
		else if (Ans == eActivityLevel)
		{
			clsFitnessProfile::enActivityLevel ActivityLevel;
			clsProfileReader::ReadActivityLevel(ActivityLevel);
			Profile.SetActivityLevel(ActivityLevel);
		}
		else if (Ans == eGoal)
		{
			clsFitnessProfile::enGoal Goal;
			clsProfileReader::ReadGoal(Goal);
			Profile.SetGoal(Goal);
		}
		else if (Ans == eAll)
		{
			_ImplementUpdateOption(eName, Profile);
			_ImplementUpdateOption(eAge, Profile);
			_ImplementUpdateOption(eWeight, Profile);
			_ImplementUpdateOption(eHeight, Profile);
			_ImplementUpdateOption(eGender, Profile);
			_ImplementUpdateOption(eBodyfat, Profile);
			_ImplementUpdateOption(eActivityLevel, Profile);
			_ImplementUpdateOption(eGoal, Profile);
		}
		else
		{
			return;
		}
	}

	static void _PrintUpdateMenu()
	{
		const string MainScreenLine = R"(


				━━━━━━━━━━━━━━ ◆  U P D A T E  M E N U  ◆ ━━━━━━━━━━━━━━

				 [01] Name
				 [02] Age
				 [03] Weight
				 [04] Height
				 [05] Gender
				 [06] Body fat
				 [07] Activity level
				 [08] Goal
				 [09] All of above
				 [10] Go back to main menu

				━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━)";

		cout << MainScreenLine;
	}

public:
	static void ShowUpdateProfileScreen(clsUser& User)
	{
		int Ans = 0;
		do {
			clsConsoleUI::ClearScreen();
			_PrintUpdateMenu();
			cout << "\n\t\t\t\tPlease choose an option [1-10]: ";
			while (!clsInputValidator::TryReadNumBetween(1, 10, Ans))
			{
				clsConsoleUI::ClearScreen();
				_PrintUpdateMenu();
				cout << clsConsoleUI::Paint("\n\t\t\t\tInvalid choice.", clsConsoleUI::Red());
				cout << "\n\t\t\t\tPlease choose an option [1-10]: ";
			}

			if (enUpdateOptions(Ans) != eNone)
			{
				clsConsoleUI::ClearScreen();
				clsFitnessProfile Profile = User.GetFitnessProfile();
				_ImplementUpdateOption(enUpdateOptions(Ans), Profile);
				User.SetFitnessProfile(Profile);

				if (User.Save())
					cout << clsConsoleUI::Paint("\n\n\t\t\t\tAccount updated successfully!", clsConsoleUI::Bold() + clsConsoleUI::Green());
				else
					cout << clsConsoleUI::Paint("\n\n\t\t\t\tCould not save your changes. Please try again.", clsConsoleUI::Red());

				cout << clsConsoleUI::Paint("\n\t\t\t\tPress [Enter] to continue...", clsConsoleUI::Bold() + clsConsoleUI::Gray());
				clsConsoleUI::Pause();
			}
		} while (enUpdateOptions(Ans) != eNone);
	}
};