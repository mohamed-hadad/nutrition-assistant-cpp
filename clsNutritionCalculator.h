
// The nutrition logic here was drafted with an AI assistant,
// because I'm not a specialist. I verified every formula against
// published references and tested the results myself.

#pragma once
#include <cmath>
#include <algorithm>
#include "clsFitnessProfile.h"

namespace NutritionConstants
{
    // ==========================================
    // 1. Age Limits
    // ==========================================
    constexpr float kTeenAge = 18.0f;   // Younger than 18 years old = teen
    constexpr float kSeniorAge = 65.0f; // 65 years old or older = senior

    // ==========================================
    // 2. Body Fat Limits (Matches clsFitnessProfile::enBodyfatLevel)
    // ==========================================
    // Male body fat % limits
    constexpr float kMaleNormalMin = 14.0f; // Under 14% = lean (low body fat)
    constexpr float kMaleHighMin = 25.0f;   // 25% or more = high body fat
    // Female body fat % limits
    constexpr float kFemaleNormalMin = 21.0f; // Under 21% = lean (low body fat)
    constexpr float kFemaleHighMin = 32.0f;   // 32% or more = high body fat

    // Average body fat % used when the user chooses a body shape category instead of an exact number
    constexpr float kMaleHighBodyfatEst = 28.0f;
    constexpr float kMaleVeryHighBodyfatEst = 35.0f;
    constexpr float kFemaleHighBodyfatEst = 35.5f;
    constexpr float kFemaleVeryHighBodyfatEst = 42.0f;

    // Category midpoints for the lower categories (used only to estimate lean body mass)
    constexpr float kMaleVeryLowBodyfatEst = 4.5f;
    constexpr float kFemaleVeryLowBodyfatEst = 12.0f;
    constexpr float kMaleLeanBodyfatEst = 9.5f;
    constexpr float kFemaleLeanBodyfatEst = 17.0f;
    constexpr float kMaleFitBodyfatEst = 15.5f;
    constexpr float kFemaleFitBodyfatEst = 22.5f;
    constexpr float kMaleAverageBodyfatEst = 21.0f;
    constexpr float kFemaleAverageBodyfatEst = 28.0f;

    // BMR formula constants
    // Katch-McArdle (used when exact body fat % is known, relies on lean body mass)
    constexpr float kKatchBase = 370.0f;
    constexpr float kKatchLbmMultiplier = 21.6f;
    // Mifflin-St Jeor (used when exact body fat % is unknown)
    constexpr float kMifflinWeightMultiplier = 10.0f;
    constexpr float kMifflinHeightMultiplier = 6.25f;
    constexpr float kMifflinAgeMultiplier = 5.0f;
    constexpr float kMifflinMaleOffset = 5.0f;
    constexpr float kMifflinFemaleOffset = -161.0f;

    // ==========================================
    // 3. BMI & Ideal Weight Constants
    // ==========================================
    constexpr float kBmiNormalMin = 21.0f;   // BMI under 21 = lean (used only if body fat is unknown)
    constexpr float kBmiHighMin = 30.0f;     // BMI 30 or more = high body weight / obesity
    constexpr float kMaleIdealBmi = 22.0f;   // Healthy target BMI for men
    constexpr float kFemaleIdealBmi = 21.5f; // Healthy target BMI for women

    // ==========================================
    // 4. Calorie Deficit (For Cut Goal = Losing Fat)
    // ==========================================
    constexpr float kDeficitLean = 0.10f;    // Cut 10% of daily calories for lean people
    constexpr float kDeficitNormal = 0.20f;  // Cut 20% of daily calories for normal people
    constexpr float kDeficitHigh = 0.23f;    // Cut 23% of daily calories for people with high body fat
    constexpr float kDeficitTeenOld = 0.12f; // Maximum 12% calorie cut for teens and seniors to stay safe

    // ==========================================
    // 5. Calorie Surplus (For Bulk Goal = Gaining Muscle)
    // ==========================================
    constexpr float kBulkPercent = 0.10f;      // Add 10% extra calories
    constexpr float kBulkMaxCalories = 380.0f; // Never add more than 380 extra calories per day

    // ==========================================
    // 6. Minimum Safe Daily Calories
    // ==========================================
    constexpr float kMinCaloriesMale = 1500.0f;   // Lowest safe daily calories for men
    constexpr float kMinCaloriesFemale = 1200.0f; // Lowest safe daily calories for women
    constexpr float kMinBmrRatio = 0.90f;         // Never go below 90% of resting calories (BMR)

    // ==========================================
    // 7. Macro Multipliers [3 Goals][5 Activity Levels]
    // Rows: 0 = Cut, 1 = Maintain, 2 = Bulk
    // Cols: 0 = Sedentary, 1 = Light, 2 = Moderate, 3 = Very, 4 = Extra
    // ==========================================
    constexpr float kProteinMultipliers[3][5] = {
         { 1.60f, 1.80f, 2.00f, 2.20f, 2.30f }, // Cut
         { 1.30f, 1.50f, 1.70f, 1.90f, 2.00f }, // Maintain
         { 1.60f, 1.80f, 2.00f, 2.10f, 2.20f }  // Bulk
    };
    constexpr float kFatMultipliers[3][5] = {
        { 0.75f, 0.75f, 0.70f, 0.65f, 0.65f }, // Cut
        { 0.85f, 0.85f, 0.85f, 0.80f, 0.75f }, // Maintain
        { 1.00f, 0.95f, 0.90f, 0.85f, 0.85f }  // Bulk
    };

    // ==========================================
    // 8. Calories per Gram & Macro Safety Rules
    // ==========================================
    constexpr float kCaloriesPerGramProtein = 4.0f;
    constexpr float kCaloriesPerGramCarb = 4.0f;
    constexpr float kCaloriesPerGramFat = 9.0f;
    constexpr float kMinFatCalorieRatio = 0.20f;
    constexpr float kSeniorProteinMin = 1.50f;
    constexpr float kMinCarbCalorieRatio = 0.15f;
    constexpr float kMinFatPerKg = 0.50f;
    constexpr float kMaleHealthyLeanRatio = 0.85f;
    constexpr float kFemaleHealthyLeanRatio = 0.78f;
    constexpr float kAdjBwExcessFactor = 0.25f;
}

// Final nutrition results shown to the user
struct stNutritionPlan
{
    float BMI = 0;            // Body Mass Index (weight-to-height score)
    float BMR = 0;            // Basal Metabolic Rate (calories burned at full rest)
    float TDEE = 0;           // Total Daily Energy Expenditure (total calories burned in a day)
    float TargetCalories = 0; // Final daily calories based on the user's goal
    float Protein = 0;        // Daily protein in grams
    float Fat = 0;            // Daily fat in grams
    float Carbs = 0;          // Daily carbohydrates in grams
};

class clsNutritionCalculator
{
private:
    // FitnessProfile profile data copied once for clean internal calculations
    float _Age = 0;
    float _Weight = 0;
    float _Height = 0;
    float _Bodyfat = 0;
    clsFitnessProfile::enBodyfatLevel _BodyfatLevel = clsFitnessProfile::eNone;
    clsFitnessProfile::enActivityLevel _ActivityLevel = clsFitnessProfile::eSedentary;
    float _ActivityMultiplier = 0;
    clsFitnessProfile::enGoal _Goal = clsFitnessProfile::eMaintain;
    bool _IsBodyfatExists = false;
    bool _IsBodyfatLevelExists = false;
    bool _IsMale = true;

    // Private constructor: copies FitnessProfile info once when Calculate() runs
    clsNutritionCalculator(const clsFitnessProfile& FitnessProfile)
    {
        _Age = FitnessProfile.GetAge();
        _Weight = FitnessProfile.GetWeight();
        _Height = FitnessProfile.GetHeight();
        _Bodyfat = FitnessProfile.GetBodyfat();
        _BodyfatLevel = FitnessProfile.GetBodyfatLevel();
        _ActivityLevel = FitnessProfile.GetActivityLevel();
        _ActivityMultiplier = FitnessProfile.GetActivityMultiplier();
        _Goal = FitnessProfile.GetGoal();
        _IsBodyfatExists = FitnessProfile.IsBodyfatExists();
        _IsBodyfatLevelExists = FitnessProfile.IsBodyfatLevelExists();
        _IsMale = FitnessProfile.IsMale();
    }

    // BMI (Body Mass Index): checks if weight is healthy for height
    float _CalcBMI() const
    {
        const float HeightMeters = _Height / 100.0f;
        return _Weight / (HeightMeters * HeightMeters);
    }

    // LBM (Lean Body Mass): total weight minus body fat
    float _CalcLBM() const
    {
        using namespace NutritionConstants;
        float Bodyfat = 0.0f;
        if (_IsBodyfatExists)
            Bodyfat = _Bodyfat;
        else if (_IsBodyfatLevelExists)
        {
            switch (_BodyfatLevel)
            {
            case clsFitnessProfile::eVeryLow:  Bodyfat = _IsMale ? kMaleVeryLowBodyfatEst : kFemaleVeryLowBodyfatEst; break;
            case clsFitnessProfile::eLean:     Bodyfat = _IsMale ? kMaleLeanBodyfatEst : kFemaleLeanBodyfatEst; break;
            case clsFitnessProfile::eFit:      Bodyfat = _IsMale ? kMaleFitBodyfatEst : kFemaleFitBodyfatEst; break;
            case clsFitnessProfile::eAverage:  Bodyfat = _IsMale ? kMaleAverageBodyfatEst : kFemaleAverageBodyfatEst; break;
            case clsFitnessProfile::eHigh:     Bodyfat = _IsMale ? kMaleHighBodyfatEst : kFemaleHighBodyfatEst; break;
            case clsFitnessProfile::eVeryHigh: Bodyfat = _IsMale ? kMaleVeryHighBodyfatEst : kFemaleVeryHighBodyfatEst; break;
            default: break;
            }
        }
        return _Weight * (1.0f - (Bodyfat / 100.0f));
    }

    // BMR (Basal Metabolic Rate): calories burned at complete rest
    float _CalcBMR(float LBM) const
    {
        using namespace NutritionConstants;
        // Katch-McArdle: more accurate when exact body fat % is known
        if (_IsBodyfatExists)
            return kKatchBase + (kKatchLbmMultiplier * LBM);
        // Mifflin-St Jeor: standard formula when exact body fat % is unknown
        if (_IsMale)
            return (kMifflinWeightMultiplier * _Weight) + (kMifflinHeightMultiplier * _Height) - (kMifflinAgeMultiplier * _Age) + kMifflinMaleOffset;
        return (kMifflinWeightMultiplier * _Weight) + (kMifflinHeightMultiplier * _Height) - (kMifflinAgeMultiplier * _Age) + kMifflinFemaleOffset;
    }

    // TDEE (Total Daily Energy Expenditure): total calories burned in a day
    float _CalcTDEE(float BMR) const
    {
        return BMR * _ActivityMultiplier;
    }

    // IBW (Ideal Body Weight): healthy reference weight based on height and gender
    float _CalcIBW() const
    {
        using namespace NutritionConstants;
        const float HeightMeters = _Height / 100.0f;
        const float IdealBmi = _IsMale ? kMaleIdealBmi : kFemaleIdealBmi;
        return IdealBmi * HeightMeters * HeightMeters;
    }

    // Target Calories: final daily calories adjusted for the user's goal
    float _CalcTargetCalories(float BMI, float BMR, float TDEE) const
    {
        using namespace NutritionConstants;
        if (_Goal == clsFitnessProfile::eMaintain)
            return TDEE;

        if (_Goal == clsFitnessProfile::eBulk)
        {
            const float Surplus = std::min(TDEE * kBulkPercent, kBulkMaxCalories);
            return TDEE + Surplus;
        }

        // Cut: reduce calories safely
        float BodyDeficit = kDeficitNormal;
        if (_IsBodyfatExists)
        {
            if (_IsMale)
            {
                if (_Bodyfat < kMaleNormalMin)     BodyDeficit = kDeficitLean;
                else if (_Bodyfat < kMaleHighMin)  BodyDeficit = kDeficitNormal;
                else                               BodyDeficit = kDeficitHigh;
            }
            else
            {
                if (_Bodyfat < kFemaleNormalMin)     BodyDeficit = kDeficitLean;
                else if (_Bodyfat < kFemaleHighMin)  BodyDeficit = kDeficitNormal;
                else                                 BodyDeficit = kDeficitHigh;
            }
        }
        else if (_IsBodyfatLevelExists)
        {
            switch (_BodyfatLevel)
            {
            case clsFitnessProfile::eVeryLow:
            case clsFitnessProfile::eLean:
                BodyDeficit = kDeficitLean;
                break;
            case clsFitnessProfile::eFit:
            case clsFitnessProfile::eAverage:
                BodyDeficit = kDeficitNormal;
                break;
            case clsFitnessProfile::eHigh:
            case clsFitnessProfile::eVeryHigh:
                BodyDeficit = kDeficitHigh;
                break;
            default:
                BodyDeficit = kDeficitNormal;
                break;
            }
        }
        else
        {
            if (BMI < kBmiNormalMin)    BodyDeficit = kDeficitLean;
            else if (BMI < kBmiHighMin) BodyDeficit = kDeficitNormal;
            else                        BodyDeficit = kDeficitHigh;
        }

        if (_Age < kTeenAge || _Age >= kSeniorAge)
            BodyDeficit = std::min(BodyDeficit, kDeficitTeenOld);

        float TargetCalories = TDEE * (1.0f - BodyDeficit);
        TargetCalories = std::max(TargetCalories, BMR * kMinBmrRatio);
        const float MinCalories = _IsMale ? kMinCaloriesMale : kMinCaloriesFemale;
        TargetCalories = std::max(TargetCalories, MinCalories);
        return std::min(TargetCalories, TDEE);
    }

    // Reference Weight: adjusted weight so people with high body fat do not get too much protein or fat
    float _CalcReferenceWeight(float LBM, float IBW) const
    {
        using namespace NutritionConstants;
        if (_IsBodyfatExists)
        {
            const float HealthyLeanRatio = _IsMale ? kMaleHealthyLeanRatio : kFemaleHealthyLeanRatio;
            return std::min(_Weight, LBM / HealthyLeanRatio);
        }
        if (_IsBodyfatLevelExists)
        {
            if (_BodyfatLevel == clsFitnessProfile::eHigh || _BodyfatLevel == clsFitnessProfile::eVeryHigh)
            {
                const float HealthyLeanRatio = _IsMale ? kMaleHealthyLeanRatio : kFemaleHealthyLeanRatio;
                return std::min(_Weight, LBM / HealthyLeanRatio);
            }
            return _Weight;
        }
        return std::min(_Weight, IBW + kAdjBwExcessFactor * (_Weight - IBW));
    }

    // Macros: splits Target Calories into daily grams of Protein, Fat, and Carbohydrates
    void _CalcMacros(stNutritionPlan& Plan, float ReferenceWeight) const
    {
        using namespace NutritionConstants;
        const int GoalIndex = _Goal - 1;
        const int ActivityIndex = _ActivityLevel - 1;

        float ProteinMultiplier = kProteinMultipliers[GoalIndex][ActivityIndex];
        if (_Age >= kSeniorAge)
            ProteinMultiplier = std::max(ProteinMultiplier, kSeniorProteinMin);
        float Protein = ReferenceWeight * ProteinMultiplier;

        const float MinFat = std::max(ReferenceWeight * kMinFatPerKg, Plan.TargetCalories * kMinFatCalorieRatio / kCaloriesPerGramFat);
        float Fat = std::max(ReferenceWeight * kFatMultipliers[GoalIndex][ActivityIndex], MinFat);

        float Carbs = (Plan.TargetCalories - (Protein * kCaloriesPerGramProtein + Fat * kCaloriesPerGramFat)) / kCaloriesPerGramCarb;

        const float MinCarbsCalories = Plan.TargetCalories * kMinCarbCalorieRatio;
        if (Carbs * kCaloriesPerGramCarb < MinCarbsCalories)
        {
            Carbs = MinCarbsCalories / kCaloriesPerGramCarb;
            Protein = (Plan.TargetCalories - Fat * kCaloriesPerGramFat - MinCarbsCalories) / kCaloriesPerGramProtein;
        }

        // Safety net: never show a negative macro even in impossible edge cases
        Plan.Protein = std::max(0.0f, Protein);
        Plan.Fat = std::max(0.0f, Fat);
        Plan.Carbs = std::max(0.0f, Carbs);
    }

    // Runs all calculation steps, passing each result explicitly to the next step
    stNutritionPlan _GeneratePlan()
    {
        stNutritionPlan Plan;

        const float BMI = _CalcBMI();
        const float LBM = _CalcLBM();
        const float BMR = _CalcBMR(LBM);
        const float TDEE = _CalcTDEE(BMR);
        const float IBW = _CalcIBW();

        Plan.BMI = BMI;
        Plan.BMR = BMR;
        Plan.TDEE = TDEE;
        Plan.TargetCalories = _CalcTargetCalories(BMI, BMR, TDEE);

        const float ReferenceWeight = _CalcReferenceWeight(LBM, IBW);
        _CalcMacros(Plan, ReferenceWeight);

        return Plan;
    }

public:
    // Main public function: takes a FitnessProfile and returns a complete daily nutrition plan
    static stNutritionPlan Calculate(const clsFitnessProfile& FitnessProfile)
    {
        clsNutritionCalculator Calculator(FitnessProfile);
        return Calculator._GeneratePlan();
    }
};
