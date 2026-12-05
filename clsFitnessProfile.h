#pragma once
#include <string>
#include "clsInputValidator.h"

using std::string;

class clsFitnessProfile
{
public:
	// ENUMS
	enum enGender { eMale = 1, eFemale = 2 };
	enum enActivityLevel { eSedentary = 1, eLightlyActive = 2, eModeratelyActive = 3, eVeryActive = 4, eExtraActive = 5 };
	enum enGoal { eCut = 1, eMaintain = 2, eBulk = 3 };
	enum enBodyfatLevel
	{
		eVeryLow = 1,    // Male: < 6%    | Female: < 14%   (Warning)
		eLean = 2,       // Male: 6–13%   | Female: 14–20%  (Low)
		eFit = 3,        // Male: 14–17%  | Female: 21–24%  (Normal)
		eAverage = 4,    // Male: 18–24%  | Female: 25–31%  (Normal)
		eHigh = 5,       // Male: 25–31%  | Female: 32–39%  (High)
		eVeryHigh = 6,   // Male: ≥ 32%   | Female: ≥ 40%   (Very High)
		eNone = 7
	};
	inline static const float MinAge = 15;
	inline static const float MaxAge = 100;
	inline static const float MinWeight = 30;
	inline static const float MaxWeight = 300;
	inline static const float MinHeight = 100;
	inline static const float MaxHeight = 250;
	inline static const float _kActivityMultiplier[5] = { 1.20f, 1.35f, 1.50f, 1.65f, 1.80f };

private:
	string _FirstName = "";
	string _LastName = "";
	float _Age = 0;
	float _Weight = 0; //KG
	float _Height = 0; //CM
	float _Bodyfat = 0;
	enBodyfatLevel _BodyfatLevel = eNone;
	enGender _Gender = eMale;
	enActivityLevel _ActivityLevel = eSedentary;
	enGoal _Goal = eMaintain;

public:
	// CONSTRUCTORS
	clsFitnessProfile() {}
	clsFitnessProfile(string FirstName, string LastName, float Age, float Weight, float Height, enGender Gender, enActivityLevel ActivityLevel, enGoal Goal)
		: _FirstName(FirstName), _LastName(LastName), _Gender(Gender), _ActivityLevel(ActivityLevel), _Goal(Goal)
	{
		SetAge(Age);
		SetWeight(Weight);
		SetHeight(Height);
	}
	clsFitnessProfile(string FirstName, string LastName, float Age, float Weight, float Height, float Bodyfat, enBodyfatLevel BodyfatLevel, enGender Gender, enActivityLevel ActivityLevel, enGoal Goal)
		: _FirstName(FirstName), _LastName(LastName), _Gender(Gender), _ActivityLevel(ActivityLevel), _Goal(Goal)
	{
		SetAge(Age);
		SetWeight(Weight);
		SetHeight(Height);
		SetBodyfat(Bodyfat);
		SetBodyfatLevel(BodyfatLevel);
	}

	// Main GETTERS
	string GetFirstName() const { return _FirstName; }
	string GetLastName() const { return _LastName; }
	string GetFullName() const { return _FirstName + ' ' + _LastName; }
	float GetAge() const { return _Age; }
	float GetWeight() const { return _Weight; }
	float GetHeight() const { return _Height; }
	float GetBodyfat() const { return _Bodyfat; }
	enBodyfatLevel GetBodyfatLevel() const { return _BodyfatLevel; }
	enGender GetGender() const { return _Gender; }
	enActivityLevel GetActivityLevel() const { return _ActivityLevel; }
	float GetActivityMultiplier() const { return _kActivityMultiplier[_ActivityLevel - 1]; }
	enGoal GetGoal() const { return _Goal; }

	// other GETTERS
	string GetGenderName() const
	{
		switch (_Gender) {
		case eMale:
			return "Male";
		case eFemale:
			return "Female";
		default:
			return "";
		}
	}
	string GetActivityLevelName() const
	{
		switch (_ActivityLevel) {
		case eSedentary:
			return "Sedentary";
		case eLightlyActive:
			return "Lightly Active";
		case eModeratelyActive:
			return "Moderately Active";
		case eVeryActive:
			return "Very Active";
		case eExtraActive:
			return "Extra Active";
		default:
			return "";
		}
	}
	string GetGoalName() const
	{
		switch (_Goal) {
		case eCut:
			return "Fat Loss (Cut)";
		case eMaintain:
			return "Weight Maintenance";
		case eBulk:
			return "Muscle Gain (Bulk)";
		default:
			return "";
		}
	}
	string GetBodyfatLevelRange() const
	{
		bool isMale = IsMale();
		if (_BodyfatLevel == eVeryLow)
		{
			if (isMale)
				return "(< 6%)";
			else
				return "(< 14%)";

		}
		else if (_BodyfatLevel == eLean)
		{
			if (isMale)
				return "(6-13%)";
			else
				return "(14-20%)";

		}
		else if (_BodyfatLevel == eFit)
		{
			if (isMale)
				return "(14-17%)";
			else
				return "(21-24%)";
		}
		else if (_BodyfatLevel == eAverage)
		{
			if (isMale)
				return "(18-24%)";
			else
				return "(25-31%)";
		}
		else if (_BodyfatLevel == eHigh)
		{
			if (isMale)
				return "(25-31%)";
			else
				return "(32-39%)";
		}
		else if (_BodyfatLevel == eVeryHigh)
		{
			if (isMale)
				return "(≥ 32%)           ";
			else
				return "(≥ 40%)           ";
		}
		else
		{
			return "";
		}
	}
	string GetBodyfatLevelName() const
	{
		switch (_BodyfatLevel) {
		case eVeryLow:
			return "Very Low " + GetBodyfatLevelRange();
		case eLean:
			return "Lean " + GetBodyfatLevelRange();
		case eFit:
			return "Fit " + GetBodyfatLevelRange();
		case eAverage:
			return "Average " + GetBodyfatLevelRange();
		case eHigh:
			return "High " + GetBodyfatLevelRange();
		case eVeryHigh:
			return "Very High " + GetBodyfatLevelRange();
		default:
			return "";
		}
	}

	//SETTERS
	bool SetFirstName(string Name)
	{
		if (clsInputValidator::IsValidStringType(Name, clsInputValidator::LettersOnly))
		{
			_FirstName = Name;
			return true;
		}
		return false;
	}
	bool SetLastName(string Name)
	{
		if (clsInputValidator::IsValidStringType(Name, clsInputValidator::LettersOnly))
		{
			_LastName = Name;
			return true;
		}
		return false;
	}
	bool SetName(string FirstName, string LastName)
	{
		const bool FirstSet = SetFirstName(FirstName);
		const bool LastSet = SetLastName(LastName);
		return FirstSet && LastSet;
	}
	bool SetAge(float Age)
	{
		if (Age < MinAge || Age > MaxAge)
			return false;
		_Age = Age;
		return true;
	}
	bool SetWeight(float Weight)
	{
		if (Weight < MinWeight || Weight > MaxWeight)
			return false;
		_Weight = Weight;
		return true;
	}
	bool SetHeight(float Height)
	{
		if (Height < MinHeight || Height > MaxHeight)
			return false;
		_Height = Height;
		return true;
	}
	bool SetBodyfat(float Bodyfat)
	{
		if (Bodyfat == 0)
		{
			_Bodyfat = 0;
			return true;
		}
		if (Bodyfat < 3 || Bodyfat > 70)
			return false;
		_Bodyfat = Bodyfat;
		return true;
	}
	void ClearBodyfat()
	{
		_Bodyfat = 0;
	}
	void SetBodyfatLevel(enBodyfatLevel BodyfatLevel)
	{
		short Level = static_cast<short>(BodyfatLevel);
		if (Level < 1 || Level > 7)
		{
			_BodyfatLevel = enBodyfatLevel::eNone;
			return;
		}
		_BodyfatLevel = BodyfatLevel;
	}
	void SetGender(enGender Gender)
	{
		_Gender = Gender;
	}
	void SetActivityLevel(enActivityLevel ActivityLevel)
	{
		_ActivityLevel = ActivityLevel;
	}
	void SetGoal(enGoal Goal)
	{
		_Goal = Goal;
	}
	bool IsBodyfatExists() const
	{
		return _Bodyfat != 0;
	}
	bool IsBodyfatLevelExists() const
	{
		return _BodyfatLevel != eNone;
	}
	bool IsMale() const
	{
		return _Gender == eMale;
	}

};