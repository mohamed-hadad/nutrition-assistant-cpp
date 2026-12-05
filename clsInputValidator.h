
// Some helpers in this file were drafted with an AI assistant.
// I reviewed, adjusted, and tested every line before keeping it.

#pragma once
#include <iostream>
#include <string>
#include <cctype>
#include <limits>
#include <cstdlib>

class clsInputValidator
{
public:
    static bool IsNumber(const std::string& s)
    {
        if (s.empty()) return false;
        std::size_t start = (s[0] == '-' || s[0] == '+') ? 1 : 0;
        if (start == s.length()) return false;

        bool dotSeen = false;
        int digitCount = 0;
        for (; start < s.length(); start++) {
            if (s[start] == '.') {
                if (dotSeen) return false;
                dotSeen = true;
            }
            else if (s[start] >= '0' && s[start] <= '9') {
                digitCount++;
                if (digitCount > 15) return false;
            }
            else {
                return false;
            }
        }
        return digitCount > 0;
    }

    template <typename T>
    static bool IsNumBetween(T Num, T From, T To) {
        return (Num >= From && Num <= To);
    }

    template <typename T>
    static bool IsValidNumBetween(const std::string& s, T From, T To) {
        if (!IsNumber(s)) return false;

        const long double Num = std::stold(s);
        return IsNumBetween<long double>(Num, From, To);
    }

    template <typename T>
    static bool TryReadNum(T& OutResult)
    {
        const std::string Num = ReadString();
        if (!IsNumber(Num))
            return false;

        const long double Value = std::stold(Num);
        if (Value < static_cast<long double>(std::numeric_limits<T>::lowest()) ||
            Value > static_cast<long double>(std::numeric_limits<T>::max()))
            return false;

        OutResult = static_cast<T>(Value);
        return true;
    }

    template <typename T>
    static bool TryReadNumBetween(T From, T To, T& OutResult)
    {
        const std::string Num = ReadString();
        if (!IsValidNumBetween(Num, From, To))
            return false;

        OutResult = static_cast<T>(std::stold(Num));
        return true;
    }

    enum enStringType { LettersOnly = 1, LettersAndNumbers };

    static bool IsValidStringType(const std::string& S1, enStringType StringType)
    {
        if (S1.empty()) return false;

        if (StringType == enStringType::LettersOnly)
        {
            bool HasLetter = false;
            for (const char& c : S1)
            {
                if (!((c >= 65 && c <= 90) || (c >= 97 && c <= 122) || c == 32))
                    return false;

                if (c != 32)
                    HasLetter = true;
            }
            return HasLetter;
        }
        else if (StringType == enStringType::LettersAndNumbers)
        {
            for (const char& c : S1)
            {
                if (!((c >= 65 && c <= 90) || (c >= 97 && c <= 122) || (c >= 48 && c <= 57)))
                    return false;
            }
            return true;
        }
        return true;
    }

    static std::string ReadString()
    {
        std::string S1 = "";
        std::getline(std::cin >> std::ws, S1);

        if (!std::cin)
        {
            std::cout << "\n\n\t\t\t\tInput closed. Exiting...\n";
            std::exit(EXIT_SUCCESS);
        }

        return S1;
    }

    static std::string ToUpper(std::string s) {
        for (char& c : s) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
        return s;
    }

    static std::string ToLower(std::string s) {
        for (char& c : s) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        return s;
    }
};