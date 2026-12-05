#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include <format>
#include <cmath>
#include "clsFitnessProfile.h"
#include "clsNutritionCalculator.h"
#include "clsConsoleUI.h"

using std::cout;
using std::string;

class clsNutritionPlanScreen
{
	enum enMacroType { eProtein = 1, eFat, eCarbs };
	static void _PrintBanner()
	{
		cout << "\t\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓";
		cout << "\n\t\t┃" << clsConsoleUI::Paint("\t\t\t\t   YOUR NUTRITION PLAN", clsConsoleUI::Bold() + clsConsoleUI::Cyan()) << "\t\t\t\t\t ┃";
		cout << "\n\t\t┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫";
	}
	static string MacroProgressBarString(const stNutritionPlan& NutritionPlan, enMacroType MacroType)
	{
		short Count = 0;

		if (NutritionPlan.TargetCalories > 0)
		{
			if (MacroType == eProtein)
				Count = static_cast<short>(((NutritionPlan.Protein * 4) / NutritionPlan.TargetCalories) * 40);
			else if (MacroType == eFat)
				Count = static_cast<short>(((NutritionPlan.Fat * 9) / NutritionPlan.TargetCalories) * 40);
			else
				Count = static_cast<short>(((NutritionPlan.Carbs * 4) / NutritionPlan.TargetCalories) * 40);
		}

		string ProgressBar = "";
		for (int i = 0; i < 40; i++)
		{
			if (i < Count)
				ProgressBar += "█";
			else
				ProgressBar += clsConsoleUI::Paint("░", clsConsoleUI::Gray());
		}

		return ProgressBar;
	}
	static void _PrintMacros(const stNutritionPlan& NutritionPlan)
	{
		float ProteinPercentage = 0;
		float FatPercentage = 0;
		float CarbsPercentage = 0;

		if (NutritionPlan.TargetCalories > 0)
		{
			ProteinPercentage = ((NutritionPlan.Protein * 4) / NutritionPlan.TargetCalories) * 100;
			FatPercentage = ((NutritionPlan.Fat * 9) / NutritionPlan.TargetCalories) * 100;
			CarbsPercentage = ((NutritionPlan.Carbs * 4) / NutritionPlan.TargetCalories) * 100;
		}

		string ProteinProgressBar = MacroProgressBarString(NutritionPlan, eProtein);
		string FatProgressBar = MacroProgressBarString(NutritionPlan, eFat);
		string CarbsProgressBar = MacroProgressBarString(NutritionPlan, eCarbs);
		cout << std::right;
		cout << "\n\t\t┃" << "\t\t\t\t\t\t\t\t\t\t\t ┃";
		cout << "\n\t\t┃" << clsConsoleUI::Paint("      PROTEIN : ", clsConsoleUI::Green()) << std::setw(15) << std::right << clsConsoleUI::Paint(std::format("{:.1f}", NutritionPlan.Protein) + "g", clsConsoleUI::Green()) << clsConsoleUI::Paint(" [" + ProteinProgressBar, clsConsoleUI::Green()) << clsConsoleUI::Paint("] ", clsConsoleUI::Green()) << "(" + std::format("{:.1f}", ProteinPercentage) + "%)" << std::setw(5) << std::format(" {:.0f}", NutritionPlan.Protein * 4) << " kcal" << "\t ┃";
		cout << "\n\t\t┃" << "\t\t\t\t\t\t\t\t\t\t\t ┃";
		cout << "\n\t\t┃" << clsConsoleUI::Paint("      FAT     : ", clsConsoleUI::Cyan()) << std::setw(15) << std::right << clsConsoleUI::Paint(std::format("{:.1f}", NutritionPlan.Fat) + "g", clsConsoleUI::Cyan()) << clsConsoleUI::Paint(" [" + FatProgressBar, clsConsoleUI::Cyan()) << clsConsoleUI::Paint("] ", clsConsoleUI::Cyan()) << "(" + std::format("{:.1f}", FatPercentage) + "%)" << std::setw(5) << std::format(" {:.0f}", NutritionPlan.Fat * 9) << " kcal" << "\t ┃";
		cout << "\n\t\t┃" << "\t\t\t\t\t\t\t\t\t\t\t ┃";
		cout << "\n\t\t┃" << clsConsoleUI::Paint("      CARBS   : ", clsConsoleUI::Yellow()) << std::setw(15) << std::right << clsConsoleUI::Paint(std::format("{:.1f}", NutritionPlan.Carbs) + "g", clsConsoleUI::Yellow()) << clsConsoleUI::Paint(" [" + CarbsProgressBar, clsConsoleUI::Yellow()) << clsConsoleUI::Paint("] ", clsConsoleUI::Yellow()) << "(" + std::format("{:.1f}", CarbsPercentage) + "%)" << std::setw(5) << std::format(" {:.0f}", NutritionPlan.Carbs * 4) << " kcal" << "\t ┃";
		cout << "\n\t\t┃" << "\t\t\t\t\t\t\t\t\t\t\t ┃";
	}
public:
	static void ShowNutritionPlanScreen(const clsFitnessProfile& FitnessProfile)
	{
		stNutritionPlan NutritionPlan = clsNutritionCalculator::Calculate(FitnessProfile);
		string Bodyfat = FitnessProfile.IsBodyfatExists() ? std::format("{:.1f}", FitnessProfile.GetBodyfat()) + "%" : (FitnessProfile.IsBodyfatLevelExists() ? FitnessProfile.GetBodyfatLevelName() : "Not provided");
		clsConsoleUI::ClearScreen();
		_PrintBanner();
		cout << std::left;
		cout << "\n\t\t┃" << std::setw(35) << clsConsoleUI::Paint(" Name : ", clsConsoleUI::Cyan()) + FitnessProfile.GetFirstName() << " ┃ ";
		cout << std::setw(18) << clsConsoleUI::Paint("Age : ", clsConsoleUI::Cyan()) + std::format("{:.0f}", FitnessProfile.GetAge()) << " ┃ ";
		cout << std::setw(24) << clsConsoleUI::Paint("Gender : ", clsConsoleUI::Cyan()) + FitnessProfile.GetGenderName() << " ┃ ";
		cout << std::setw(38) << clsConsoleUI::Paint("Goal : ", clsConsoleUI::Cyan()) + FitnessProfile.GetGoalName() << "┃";
		cout << "\n\t\t┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫";
		cout << std::left;
		cout << "\n\t\t┃" << std::setw(55) << clsConsoleUI::Paint(" CURRENT STATUS", clsConsoleUI::Bold() + clsConsoleUI::Cyan()) << "┃" << clsConsoleUI::Paint(" METRICS & ESTIMATES", clsConsoleUI::Bold() + clsConsoleUI::Cyan()) << "\t\t\t ┃";
		cout << "\n\t\t┃" << clsConsoleUI::Paint("  Weight    : ", clsConsoleUI::Cyan()) << std::setw(6) << std::right << std::to_string(short(FitnessProfile.GetWeight())) + " kg" << std::setw(25) << "┃" << clsConsoleUI::Paint("  BMI  : ", clsConsoleUI::Cyan()) << std::format("{:.1f}", NutritionPlan.BMI) << "\t\t\t\t ┃";
		cout << "\n\t\t┃" << clsConsoleUI::Paint("  Height    : ", clsConsoleUI::Cyan()) << std::setw(6) << std::right << std::to_string(short(FitnessProfile.GetHeight())) + " cm" << std::setw(25) << "┃" << clsConsoleUI::Paint("  BMR  : ", clsConsoleUI::Cyan()) << std::format("{:.1f}", NutritionPlan.BMR) << clsConsoleUI::Paint(" (Resting calories)", clsConsoleUI::Gray()) << "\t\t ┃";
		cout << "\n\t\t┃" << clsConsoleUI::Paint("  Activity  : ", clsConsoleUI::Cyan()) << std::setw(28) << std::left << FitnessProfile.GetActivityLevelName() << "┃" << clsConsoleUI::Paint("  TDEE : ", clsConsoleUI::Cyan()) << std::format("{:.1f}", NutritionPlan.TDEE) << clsConsoleUI::Paint(" (Maintenance calories)", clsConsoleUI::Gray()) << "\t ┃";
		cout << "\n\t\t┃" << clsConsoleUI::Paint("  Body Fat  : ", clsConsoleUI::Cyan()) << std::setw(28) << std::left << Bodyfat << "┃\t\t\t\t\t\t ┃";

		cout << "\n\t\t┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫";
		cout << "\n\t\t┃" << clsConsoleUI::Paint(" DAILY TARGET : " + std::format(" {:.2f}", NutritionPlan.TargetCalories) + " kcal/day", clsConsoleUI::Bold() + clsConsoleUI::Green()) << "\t\t\t\t\t\t\t ┃";
		cout << "\n\t\t┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫";
		cout << "\n\t\t┃" << clsConsoleUI::Paint(" MACRONUTRIENT BREAKDOWN:", clsConsoleUI::Bold() + clsConsoleUI::Cyan()) << "\t\t\t\t\t\t\t\t ┃";
		_PrintMacros(NutritionPlan);
		cout << "\n\t\t┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫";
		if (FitnessProfile.IsBodyfatExists())
			cout << "\n\t\t┃" << clsConsoleUI::Paint(" [+] High-precision plan calculated using your exact body fat %.", clsConsoleUI::Green()) << "\t\t\t ┃";
		else
		{
			cout << "\n\t\t┃" << clsConsoleUI::Paint(" [!] Estimated body fat used - enter your exact body fat % in", clsConsoleUI::Yellow()) << "\t\t\t\t ┃";
			cout << "\n\t\t┃" << clsConsoleUI::Paint("     Update Profile for the most accurate calories and macros.", clsConsoleUI::Yellow()) << "\t\t\t\t ┃";
		}

		cout << "\n\t\t┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫";
		cout << "\n\t\t┃" << clsConsoleUI::Paint(" [i] Update your weight, activity level, and goal regularly so your", clsConsoleUI::Bold() + clsConsoleUI::Yellow()) << "\t\t\t ┃";
		cout << "\n\t\t┃" << clsConsoleUI::Paint("     daily targets stay aligned as your body changes.", clsConsoleUI::Bold() + clsConsoleUI::Yellow()) << "\t\t\t\t\t ┃";
		cout << "\n\t\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛";
		cout << clsConsoleUI::Paint("\n\t\t Press [Enter] to return to main menu...", clsConsoleUI::Bold() + clsConsoleUI::Gray());
		clsConsoleUI::Pause();
	}
};