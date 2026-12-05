#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <map>
#include <cstddef>
#include "clsFitnessProfile.h"
#include "clsInputValidator.h"

using std::string;

class clsUser
{
private:
	string _Username = "";
	string _Password = "";
	clsFitnessProfile _FitnessProfile; // Composition (Each User must HAS-A Fitness Profile)
	inline static std::map<string, clsUser> _UsersMap;
	inline static bool _IsMapLoaded = false;
	inline static string UsersFileName = "Users.txt";

	static std::vector<string> _Split(const string& Line, const string& Delim)
	{
		std::vector<string> Parts;

		if (Delim.empty())
		{
			if (!Line.empty())
				Parts.push_back(Line);
			return Parts;
		}

		string Remaining = Line;
		std::size_t Pos = 0;

		while ((Pos = Remaining.find(Delim)) != string::npos)
		{
			Parts.push_back(Remaining.substr(0, Pos));
			Remaining.erase(0, Pos + Delim.length());
		}

		if (!Remaining.empty())
			Parts.push_back(Remaining);

		return Parts;
	}
	// Convertion Between UserTextFormat and UserObj
	static clsUser _ConvertUserTextFormatToUserObj(string UserTextFormat)
	{
		std::vector<string> vUser =_Split(UserTextFormat, "||");
		if (vUser.size() < 12)
			return clsUser();

		try
		{
			int BodyfatLevel = std::stoi(vUser[8]);
			int Gender = std::stoi(vUser[9]);
			int ActivityLevel = std::stoi(vUser[10]);
			int Goal = std::stoi(vUser[11]);

			if (BodyfatLevel < 1 || BodyfatLevel > 7)   return clsUser();
			if (Gender < 1 || Gender > 2)               return clsUser();
			if (ActivityLevel < 1 || ActivityLevel > 5) return clsUser();
			if (Goal < 1 || Goal > 3)                   return clsUser();

			clsUser User(
				clsInputValidator::ToLower(vUser[0]),
				vUser[1],
				vUser[2],
				vUser[3],
				std::stof(vUser[4]),
				std::stof(vUser[5]),
				std::stof(vUser[6]),
				std::stof(vUser[7]),
				static_cast<clsFitnessProfile::enBodyfatLevel>(BodyfatLevel),
				static_cast<clsFitnessProfile::enGender>(Gender),
				static_cast<clsFitnessProfile::enActivityLevel>(ActivityLevel),
				static_cast<clsFitnessProfile::enGoal>(Goal)
			);

			// A zero here means a setter silently refused the number, so the line is corrupt
			const clsFitnessProfile& Profile = User.GetFitnessProfile();
			if (Profile.GetAge() == 0 || Profile.GetWeight() == 0 || Profile.GetHeight() == 0)
				return clsUser();

			return User;
		}
		catch (...)
		{
			return clsUser();
		}
	}

	static string _ConvertUserObjToUserTextFormat(const clsUser& User, const string Delim = "||")
	{
		string UserTextFormat = "";
		UserTextFormat += clsInputValidator::ToLower(User._Username) + Delim;
		UserTextFormat += User._Password + Delim;
		UserTextFormat += User._FitnessProfile.GetFirstName() + Delim;
		UserTextFormat += User._FitnessProfile.GetLastName() + Delim;
		UserTextFormat += std::to_string(User._FitnessProfile.GetAge()) + Delim;
		UserTextFormat += std::to_string(User._FitnessProfile.GetWeight()) + Delim;
		UserTextFormat += std::to_string(User._FitnessProfile.GetHeight()) + Delim;
		UserTextFormat += std::to_string(User._FitnessProfile.GetBodyfat()) + Delim;
		UserTextFormat += std::to_string(User._FitnessProfile.GetBodyfatLevel()) + Delim;
		UserTextFormat += std::to_string(User._FitnessProfile.GetGender()) + Delim;
		UserTextFormat += std::to_string(User._FitnessProfile.GetActivityLevel()) + Delim;
		UserTextFormat += std::to_string(User._FitnessProfile.GetGoal());
		return UserTextFormat;
	}

	// FILES
	static void _LoadUsersFromFileToMap()
	{
		std::fstream UsersFile(UsersFileName, std::ios::in);

		if (UsersFile.is_open())
		{
			string UserLineTextFormat;
			while (std::getline(UsersFile, UserLineTextFormat))
			{
				if (!UserLineTextFormat.empty())
				{
					clsUser User = _ConvertUserTextFormatToUserObj(UserLineTextFormat);
					if (!User.IsEmpty())
						_UsersMap[User._Username] = User;
				}
			}
			UsersFile.close();
		}
		_IsMapLoaded = true;
	}

	static bool _SaveUsersFromMapToFile()
	{
		std::fstream UsersFile(UsersFileName, std::ios::out);
		if (!UsersFile.is_open())
			return false;

		for (auto& Pair : _UsersMap)
		{
			UsersFile << _ConvertUserObjToUserTextFormat(Pair.second) << std::endl;
		}
		UsersFile.close();
		return true;
	}

	static bool _AppendUserToFile(const clsUser& User)
	{
		std::fstream UsersFile(UsersFileName, std::ios::out | std::ios::app);
		if (!UsersFile.is_open())
			return false;

		UsersFile << _ConvertUserObjToUserTextFormat(User) << std::endl;
		UsersFile.close();
		return true;
	}

public:
	clsUser() {}
	clsUser(string Username, string Password, clsFitnessProfile FitnessProfile) : _Username(clsInputValidator::ToLower(Username)), _Password(Password), _FitnessProfile(FitnessProfile) {}
	clsUser(string Username, string Password, string FirstName, string LastName, float Age, float Weight, float Height, clsFitnessProfile::enGender Gender, clsFitnessProfile::enActivityLevel ActivityLevel, clsFitnessProfile::enGoal Goal) :
		_Username(clsInputValidator::ToLower(Username)), _Password(Password), _FitnessProfile(FirstName, LastName, Age, Weight, Height, Gender, ActivityLevel, Goal) {
	}
	clsUser(string Username, string Password, string FirstName, string LastName, float Age, float Weight, float Height, float Bodyfat, clsFitnessProfile::enBodyfatLevel BodyfatLevel, clsFitnessProfile::enGender Gender, clsFitnessProfile::enActivityLevel ActivityLevel, clsFitnessProfile::enGoal Goal) :
		_Username(clsInputValidator::ToLower(Username)), _Password(Password), _FitnessProfile(FirstName, LastName, Age, Weight, Height, Bodyfat, BodyfatLevel, Gender, ActivityLevel, Goal) {
	}

	const string& GetUsername() const { return _Username; }
	const clsFitnessProfile& GetFitnessProfile() const { return _FitnessProfile; }

	void SetFitnessProfile(const clsFitnessProfile& FitnessProfile)
	{
		_FitnessProfile = FitnessProfile;
	}

	static bool IsUsernameExists(const string& Username)
	{
		if (!_IsMapLoaded)
			_LoadUsersFromFileToMap();
		return (_UsersMap.find(clsInputValidator::ToLower(Username)) != _UsersMap.end());
	}

	static clsUser* FindUserByUsername(const string& Username)
	{
		if (!_IsMapLoaded)
			_LoadUsersFromFileToMap();

		auto it = _UsersMap.find(clsInputValidator::ToLower(Username));
		if (it == _UsersMap.end())
			return nullptr;

		return &it->second;
	}

	static bool IsValidCredentials(const string& Username, const string& Password)
	{
		clsUser* User = FindUserByUsername(Username);
		return (User != nullptr && User->_Password == Password);
	}

	bool IsEmpty() const
	{
		return this->_Username.empty();
	}

	bool Save()
	{
		if (IsEmpty())
			return false;

		if (!_IsMapLoaded)
			_LoadUsersFromFileToMap();

		const string Key = clsInputValidator::ToLower(_Username);
		const bool IsNewUser = (_UsersMap.find(Key) == _UsersMap.end());

		_UsersMap[Key] = *this;

		if (IsNewUser)
			return _AppendUserToFile(*this);

		return _SaveUsersFromMapToFile();
	}
};