//
// Created by Louis-Philippe on 7/9/2026.
//
#ifndef TOTALBATTLE2D_DATE_H
#define TOTALBATTLE2D_DATE_H
#pragma once
#include <string>
/*
* Simple calendar: 1 turn = 1 season, 4 turns = 1 year
*/
namespace Date {

    enum class Season { Winter, Spring, Summer, Autumn };

    constexpr int kTurnsPerYear = 4;

    // startYear/startSeason chosen in GameApp
    void GetCurrentDate(int currentTurn, int &outYear, Season &outSeason,
                        int startYear = 1, Season startSeason = Season::Winter);

    std::string GetDateString(int currentTurn, int startYear = 1, Season startSeason = Season::Winter);

    Season GetCurrentSeason(int currentTurn, Season startSeason = Season::Winter);

    std::string GetSeasonName(Season season);
}




#endif //TOTALBATTLE2D_DATE_H
