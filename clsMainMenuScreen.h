#pragma once
#include <iostream>
#include <string>
#include "clsUser.h"
#include "clsInputValidator.h"
#include "clsNutritionPlanScreen.h"
#include "clsProfileInfoScreen.h"
#include "clsUpdateProfileInfoScreen.h"
#include "clsConsoleUI.h"

using std::cout;
using std::string;

class clsMainMenuScreen
{
private:
	enum enMainOptions { eNutritionPlan = 1, eProfileInfo, eUpdateInfo, eLogout, eExit };

	inline static void _ImplementMainScreenOption(enMainOptions Ans, clsUser& User)
	{
		switch (Ans)
		{
		case eNutritionPlan:
			clsNutritionPlanScreen::ShowNutritionPlanScreen(User.GetFitnessProfile());
			break;
		case eProfileInfo:
			clsProfileInfoScreen::ShowProfileInfoScreen(User.GetFitnessProfile());
			break;
		case eUpdateInfo:
			clsUpdateProfileInfoScreen::ShowUpdateProfileScreen(User);
			break;
		case eLogout:
			return;
		case eExit:
			return;
		default:
			return;
		}
		return;
	}
	static void _PrintMainMenu()
	{
		const string MainScreenLine = R"(


				━━━━━━━━━━━━━━━━━ ◆   M A I N  M E N U  ◆ ━━━━━━━━━━━━━━━━━

				 [1] View Nutrition Plan
				 [2] View Profile Information
				 [3] Update Profile Information
				 [4] Logout
				 [5] Exit

				━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━)";

		cout << MainScreenLine;
	}
public:
	static bool ShowMainMenuScreen(clsUser& User)
	{
		enMainOptions MainOption = eNutritionPlan;
		do {
			clsConsoleUI::ClearScreen();
			cout << clsConsoleUI::Paint("Welcome back, " + User.GetFitnessProfile().GetFirstName() + ".", clsConsoleUI::Bold() + clsConsoleUI::Green());
			_PrintMainMenu();
			cout << "\n\t\t\t\tChoose an option [1-5]: ";
			int Ans;
			while (!clsInputValidator::TryReadNumBetween(1, 5, Ans))
			{
				clsConsoleUI::ClearScreen();
				cout << clsConsoleUI::Paint("Welcome back, " + User.GetFitnessProfile().GetFirstName() + ".", clsConsoleUI::Bold() + clsConsoleUI::Green());
				_PrintMainMenu();
				cout << clsConsoleUI::Paint("\n\t\t\t\tInvalid choice.", clsConsoleUI::Red());
				cout << "\n\t\t\t\tPlease choose an option [1-5]: ";
			}
			MainOption = enMainOptions(Ans);
			_ImplementMainScreenOption(enMainOptions(Ans), User);
		} while (MainOption != eLogout && MainOption != eExit);
		return MainOption != eExit;
	}
};