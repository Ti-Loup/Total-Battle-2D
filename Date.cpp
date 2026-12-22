//
// Created by Louis-Philippe on 7/9/2026.
//

#include "Date.h"

namespace Date {
    void GetCurrentDate(int currentTurn, int &outYear, Season &outSeason,
                        int startYear, Season startSeason) {
        int totalSeasons = static_cast<int>(startSeason) + (currentTurn - 1); // Turn 1 = starting season
        outYear = startYear + ((static_cast<int>(startSeason) + 3) % 4 + currentTurn - 1) / 4; // every spring new year start spring end spring
        outSeason = static_cast<Season>(totalSeasons % kTurnsPerYear);
    }

    std::string GetDateString(int currentTurn, int startYear, Season startSeason) {
        int year = 0;
        Season season = startSeason;
        GetCurrentDate(currentTurn, year, season, startYear, startSeason);
        return GetSeasonName(season) + ", Year " + std::to_string(year);
    }

    Season GetCurrentSeason(int currentTurn, Season startSeason) {
        int totalSeasons = static_cast<int>(startSeason) + (currentTurn - 1);
        return static_cast<Season>(totalSeasons % kTurnsPerYear);
    }

    std::string GetSeasonName(Season season) {
        switch (season) {
            case Season::Winter: return "Winter";
            case Season::Spring: return "Spring";
            case Season::Summer: return "Summer";
            case Season::Autumn: return "Autumn";
        }
        return "";
    }
}