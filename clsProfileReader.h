#pragma once
#include <iostream>
#include <string>
#include <cstddef>
#include "clsUser.h"
#include "clsFitnessProfile.h"
#include "clsInputValidator.h"
#include "clsConsoleUI.h"

using std::cout;
using std::string;

class clsProfileReader
{
	inline static const string _InvalidInputErrorMessage = "Invalid input.";
	inline static const std::size_t MaxNameLength = 15;
	inline static const std::size_t MaxUsernameLength = 20;

	static void PrintBodyfatInputMethod()
	{
		cout << "\n\t\t\t\t━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";
		cout << "\n\t\t\t\t        HOW DO YOU WANT TO ENTER YOUR BODY FAT?";
		cout << "\n\t\t\t\t━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";
		cout << clsConsoleUI::Paint("\n\n\t\t\t\t [1] Enter exact number", clsConsoleUI::Bold()) << clsConsoleUI::Paint(" (RECOMMENDED)", clsConsoleUI::Green());
		cout << clsConsoleUI::Paint("\n\t\t\t\t     Best if you know your body fat %", clsConsoleUI::Gray());
		cout << clsConsoleUI::Paint("\n\t\t\t\t     (from a smart scale, gym test, or DEXA scan).", clsConsoleUI::Gray());
		cout << clsConsoleUI::Paint("\n\t\t\t\t     Most accurate for BMR and calories.", clsConsoleUI::Gray());
		cout << clsConsoleUI::Paint("\n\n\t\t\t\t [2] Choose a category", clsConsoleUI::Bold()) << clsConsoleUI::Paint(" (less accurate)", clsConsoleUI::Gray());
		cout << clsConsoleUI::Paint("\n\t\t\t\t     Best if you don't know your exact number.", clsConsoleUI::Gray());
		cout << clsConsoleUI::Paint("\n\t\t\t\t     Pick the one that looks closest to your body.", clsConsoleUI::Gray());
		cout << clsConsoleUI::Paint("\n\t\t\t\t     Good for calories. BMR uses a standard formula.", clsConsoleUI::Gray());
		cout << clsConsoleUI::Paint("\n\n\t\t\t\t [3] Skip", clsConsoleUI::Bold()) << clsConsoleUI::Paint(" (Least Accurate)", clsConsoleUI::Gray());
		cout << clsConsoleUI::Paint("\n\t\t\t\t     If you don't know and can't guess.", clsConsoleUI::Gray());
		cout << clsConsoleUI::Paint("\n\t\t\t\t     We will estimate from your weight and height.", clsConsoleUI::Gray());
		cout << "\n\t\t\t\t━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";
	}
	static void PrintBodyfatLevelList()
	{
		const string BodyfatLevelTable = R"(
		     ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
		     ┌───┬────────────┬──────────┬──────────┬───────────────────────────────────────────┐
		     │ # │   Level    │   Male   │  Female  │            What it looks like             │
		     ├───┼────────────┼──────────┼──────────┼───────────────────────────────────────────┤
		     │   │            │          │          │ Very little fat. Muscles and veins        │
		     │ 1 │  Very Low  │  < 6%    │  < 14%   │ are visible.                              │
		     │   │            │          │          │ May be unsafe. Consult a professional.    │
		     ├───┼────────────┼──────────┼──────────┼───────────────────────────────────────────┤
		     │   │            │          │          │ Little fat. Muscles are clearly visible.  │
		     │ 2 │    Lean    │ 6 - 13%  │ 14 - 20% │ You look lean.                            │
		     │   │            │          │          │                                           │
		     ├───┼────────────┼──────────┼──────────┼───────────────────────────────────────────┤
		     │   │            │          │          │ Toned and healthy. Muscles are visible    │
		     │ 3 │    Fit     │ 14 - 17% │ 21 - 24% │ but not very sharp.                       │
		     │   │            │          │          │                                           │
		     ├───┼────────────┼──────────┼──────────┼───────────────────────────────────────────┤
		     │   │            │          │          │ Normal amount of fat. You look healthy.   │
		     │ 4 │  Average   │ 18 - 24% │ 25 - 31% │ Muscles are not visible.                  │
		     │   │            │          │          │                                           │
		     ├───┼────────────┼──────────┼──────────┼───────────────────────────────────────────┤
		     │ 5 │    High    │ 25 - 31% │ 32 - 39% │ Extra fat. Your belly is clearly visible. │
		     ├───┼────────────┼──────────┼──────────┼───────────────────────────────────────────┤
		     │   │            │          │          │ A lot of fat. Your belly is large.        │
		     │ 6 │ Very High  │   32%+   │   40%+   │ Linked to obesity. Consider medical       │
		     │   │            │          │          │ advice.                                   │
		     └───┴────────────┴──────────┴──────────┴───────────────────────────────────────────┘
		     ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━)";

		cout << BodyfatLevelTable;
	}
	static void ReadBodyfatLevel(clsFitnessProfile::enBodyfatLevel& BodyfatLevel)
	{
		PrintBodyfatLevelList();
		short Ans = 0;
		cout << "\n\t\t     Choose [1-6]: ";
		while (!clsInputValidator::TryReadNumBetween<short>(1, 6, Ans))
		{
			cout << clsConsoleUI::Paint("\n\t\t     " + _InvalidInputErrorMessage, clsConsoleUI::Red());
			cout << "\n\t\t     Choose [1-6]: ";
		}
		BodyfatLevel = clsFitnessProfile::enBodyfatLevel(Ans);
	}
	static void ReadExactBodyfat(float& Bodyfat, bool IsMale)
	{
		const float MinBodyfat = IsMale ? 3.0f : 10.0f; // Essential fat: ~3% men, ~10% women
		cout << "\n\t\t\t\tEnter your body fat %: ";
		while (!clsInputValidator::TryReadNumBetween<float>(MinBodyfat, 70.0f, Bodyfat))
		{
			cout << clsConsoleUI::Paint("\n\t\t\t\t" + _InvalidInputErrorMessage, clsConsoleUI::Red());
			cout << "\n\t\t\t\tBody fat % must be between " << MinBodyfat << " and 70. Try again: ";
		}
	}
	static void PrintGenderList()
	{
		cout << "\n\n\t\t\t\t━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
		cout << "\n\t\t\t\t [1] Male";
		cout << "\n\t\t\t\t [2] Female";
		cout << "\n\n\t\t\t\t━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
		cout << "\t\t\t\tChoose your gender [1-2]: ";
	}
	static void PrintActivityLevelList()
	{
		cout << "\n\n\t\t\t\t━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
		cout << "\n\t\t\t\t [1] Sedentary          " << clsConsoleUI::Paint("(Little or no exercise)", clsConsoleUI::Gray());
		cout << "\n\t\t\t\t [2] Lightly Active     " << clsConsoleUI::Paint("(Light exercise 1-3 days/week)", clsConsoleUI::Gray());
		cout << "\n\t\t\t\t [3] Moderately Active  " << clsConsoleUI::Paint("(Moderate exercise 3-5 days/week)", clsConsoleUI::Gray());
		cout << "\n\t\t\t\t [4] Very Active        " << clsConsoleUI::Paint("(Hard exercise 6-7 days/week)", clsConsoleUI::Gray());
		cout << "\n\t\t\t\t [5] Extra Active       " << clsConsoleUI::Paint("(Athlete / Physical job)", clsConsoleUI::Gray());
		cout << "\n\n\t\t\t\t━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
		cout << "\t\t\t\tChoose your activity level [1-5]: ";
	}
	static void PrintGoalList()
	{
		cout << "\n\n\t\t\t\t━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
		cout << "\n\t\t\t\t [1] Cut         " << clsConsoleUI::Paint("(Fat Loss)", clsConsoleUI::Gray());
		cout << "\n\t\t\t\t [2] Maintain    " << clsConsoleUI::Paint("(Weight Maintenance)", clsConsoleUI::Gray());
		cout << "\n\t\t\t\t [3] Bulk        " << clsConsoleUI::Paint("(Muscle Gain)", clsConsoleUI::Gray());
		cout << "\n\n\t\t\t\t━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
		cout << "\t\t\t\tChoose your goal [1-3]: ";
	}
public:
	static void ReadUsername(string& Username)
	{
		cout << "\t\t\t\tEnter username: ";
		bool IsValidUsername, IsUserExists;
		do {
			Username = clsInputValidator::ReadString();
			IsValidUsername = clsInputValidator::IsValidStringType(Username, clsInputValidator::LettersAndNumbers) && Username.length() <= MaxUsernameLength;
			IsUserExists = clsUser::IsUsernameExists(Username);

			if (!IsValidUsername)
			{
				cout << clsConsoleUI::Paint("\n\t\t\t\tInvalid username.", clsConsoleUI::Red());
				cout << "\n\t\t\t\tUsername can only contain letters and numbers (max " + std::to_string(MaxUsernameLength) + " characters).\n\t\t\t\tTry again: ";
			}
			else if (IsUserExists)
			{
				cout << clsConsoleUI::Paint("\n\t\t\t\tUsername already taken.", clsConsoleUI::Red());
				cout << "\n\t\t\t\tTry another username: ";
			}
		} while (!IsValidUsername || IsUserExists);
	}
	static void ReadPassword(string& Password)
	{
		cout << "\n\t\t\t\tEnter password: ";
		Password = clsInputValidator::ReadString();
		while (Password.find("|") != string::npos || Password.find(' ') != string::npos) {
			cout << clsConsoleUI::Paint("\n\t\t\t\tInvalid password.", clsConsoleUI::Red());
			cout << "\n\t\t\t\tPassword cannot contain '|' or Space. Try again: ";
			Password = clsInputValidator::ReadString();
		}
	}
	static void ReadName(string& FirstName, string& LastName)
	{
		cout << "\n\t\t\t\tEnter first name: ";
		bool IsValidName;
		do {
			FirstName = clsInputValidator::ReadString();
			IsValidName = clsInputValidator::IsValidStringType(FirstName, clsInputValidator::LettersOnly) && FirstName.length() <= MaxNameLength;
			if (!IsValidName)
			{
				cout << clsConsoleUI::Paint("\n\t\t\t\tInvalid name.", clsConsoleUI::Red());
				cout << "\n\t\t\t\tFirst name can only contain letters (max " + std::to_string(MaxNameLength) + " characters).\n\t\t\t\tTry again: ";
			}
		} while (!IsValidName);

		cout << "\n\t\t\t\tEnter last name: ";
		do {
			LastName = clsInputValidator::ReadString();
			IsValidName = clsInputValidator::IsValidStringType(LastName, clsInputValidator::LettersOnly) && LastName.length() <= MaxNameLength;
			if (!IsValidName)
			{
				cout << clsConsoleUI::Paint("\n\t\t\t\tInvalid name.", clsConsoleUI::Red());
				cout << "\n\t\t\t\tLast name can only contain letters (max " + std::to_string(MaxNameLength) + " characters).\n\t\t\t\tTry again: ";
			}
		} while (!IsValidName);
	}
	static void ReadAge(float& Age)
	{
		cout << "\n\t\t\t\tEnter your age: ";
		while (!clsInputValidator::TryReadNumBetween(clsFitnessProfile::MinAge, clsFitnessProfile::MaxAge, Age))
		{
			cout << clsConsoleUI::Paint("\n\t\t\t\t" + _InvalidInputErrorMessage, clsConsoleUI::Red());
			cout << "\n\t\t\t\tAge must be between " << clsFitnessProfile::MinAge << " and " << clsFitnessProfile::MaxAge << " years. Try again: ";
		}
	}
	static void ReadWeight(float& Weight)
	{
		cout << "\n\t\t\t\tEnter your weight (kg): ";
		while (!clsInputValidator::TryReadNumBetween(clsFitnessProfile::MinWeight, clsFitnessProfile::MaxWeight, Weight))
		{
			cout << clsConsoleUI::Paint("\n\t\t\t\t" + _InvalidInputErrorMessage, clsConsoleUI::Red());
			cout << "\n\t\t\t\tWeight must be between " << clsFitnessProfile::MinWeight << " and " << clsFitnessProfile::MaxWeight << " kg. Try again: ";
		}
	}
	static void ReadHeight(float& Height)
	{
		cout << "\n\t\t\t\tEnter your height (cm): ";
		while (!clsInputValidator::TryReadNumBetween(clsFitnessProfile::MinHeight, clsFitnessProfile::MaxHeight, Height))
		{
			cout << clsConsoleUI::Paint("\n\t\t\t\t" + _InvalidInputErrorMessage, clsConsoleUI::Red());
			cout << "\n\t\t\t\tHeight must be between " << clsFitnessProfile::MinHeight << " and " << clsFitnessProfile::MaxHeight << " cm. Try again: ";
		}
	}
	static void ReadBodyfat(float& Bodyfat, clsFitnessProfile::enBodyfatLevel& BodyfatLevel, bool IsMale)
	{
		Bodyfat = 0;
		BodyfatLevel = clsFitnessProfile::eNone;

		short Ans = 0;
		PrintBodyfatInputMethod();
		cout << "\n\t\t\t\tChoose [1-3]: ";
		while (!clsInputValidator::TryReadNumBetween<short>(1, 3, Ans))
		{
			cout << clsConsoleUI::Paint("\n\t\t\t\t" + _InvalidInputErrorMessage, clsConsoleUI::Red());
			cout << "\n\t\t\t\tChoose [1-3]: ";
		}

		if (Ans == 1)
			ReadExactBodyfat(Bodyfat, IsMale);
		else if (Ans == 2)
			ReadBodyfatLevel(BodyfatLevel);
	}
	static void ReadGender(clsFitnessProfile::enGender& Gender)
	{
		int Choice = 0;
		PrintGenderList();
		while (!clsInputValidator::TryReadNumBetween(1, 2, Choice))
		{
			cout << clsConsoleUI::Paint("\n\t\t\t\t" + _InvalidInputErrorMessage, clsConsoleUI::Red());
			cout << "\n\t\t\t\tSelect an option [1-2]: ";
		}
		Gender = clsFitnessProfile::enGender(Choice);
	}
	static void ReadActivityLevel(clsFitnessProfile::enActivityLevel& ActivityLevel)
	{
		int Choice = 0;
		PrintActivityLevelList();
		while (!clsInputValidator::TryReadNumBetween(1, 5, Choice))
		{
			cout << clsConsoleUI::Paint("\n\t\t\t\t" + _InvalidInputErrorMessage, clsConsoleUI::Red());
			cout << "\n\t\t\t\tSelect an option [1-5]: ";
		}
		ActivityLevel = clsFitnessProfile::enActivityLevel(Choice);
	}
	static void ReadGoal(clsFitnessProfile::enGoal& Goal)
	{
		int Choice = 0;
		PrintGoalList();
		while (!clsInputValidator::TryReadNumBetween(1, 3, Choice))
		{
			cout << clsConsoleUI::Paint("\n\t\t\t\t" + _InvalidInputErrorMessage, clsConsoleUI::Red());
			cout << "\n\t\t\t\tSelect an option [1-3]: ";
		}
		Goal = clsFitnessProfile::enGoal(Choice);
	}
};