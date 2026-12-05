#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include <format>
#include "clsFitnessProfile.h"
#include "clsConsoleUI.h"

using std::cout;
using std::string;

inline void printRow(const string label, const string value) {
	cout << "\t\t\t\t┃ " << std::left << std::setw(24) << clsConsoleUI::Paint(label, clsConsoleUI::Cyan()) << "┃ " << std::left << std::setw(39) << value << " ┃\n";
}

class clsProfileInfoScreen
{
public:
	static void ShowProfileInfoScreen(const clsFitnessProfile& Profile)
	{
		clsConsoleUI::ClearScreen();
		cout << "\n\n\n";
		cout << "\t\t\t\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n";
		cout << "\t\t\t\t┃                  " << clsConsoleUI::Paint("P R O F I L E  I N F O", clsConsoleUI::Cyan() + clsConsoleUI::Bold()) << "                  ┃\n";
		cout << "\t\t\t\t┣━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫\n";
		printRow("Name", Profile.GetFullName());
		printRow("Age", std::format("{:.0f}", Profile.GetAge()) + " years");
		printRow("Weight", std::format("{:.0f}", Profile.GetWeight()) + " kg");
		printRow("Height", std::format("{:.0f}", Profile.GetHeight()) + " cm");
		printRow("Body fat", Profile.IsBodyfatExists() ? std::format("{:.1f}", Profile.GetBodyfat()) + " %" : "Not provided");
		printRow("Body fat level", Profile.IsBodyfatLevelExists() ? Profile.GetBodyfatLevelName() : "Not provided");
		printRow("Gender", Profile.GetGenderName());
		printRow("Activity level", Profile.GetActivityLevelName());
		printRow("Goal", Profile.GetGoalName());
		cout << "\t\t\t\t┗━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛";
		cout << clsConsoleUI::Paint("\n\t\t\t\t Press [Enter] to return to main menu...", clsConsoleUI::Bold() + clsConsoleUI::Gray());
		clsConsoleUI::Pause();
	}
};
