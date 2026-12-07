//
// Created by lpgau on 2026-11-30.
//

#ifndef TOTALBATTLE2D_NAMEGENERATOR_H
#define TOTALBATTLE2D_NAMEGENERATOR_H
#include <unordered_map>
#include <vector>
#include <string>
#include <SDL3/SDL.h>
#include "Province.h"

/*
 *
 *Name database to collect them. based on faction culture
 *knights will have different names then Samurai for exemple
 * First kings ain't
 */
struct NameGeneratorData {
    std::vector<std::string> firstMaleName;
    std::vector<std::string> lastMaleName;
    std::vector<std::string> firstFemaleName;
    std::vector<std::string> lastFemaleName;
};

inline const NameGeneratorData& getNameGeneratorData(FactionZone faction) {
    static const std::unordered_map<FactionZone, NameGeneratorData> database = {
        {
            FactionZone::Knight, {
                {
                    "firstName1", "firstName2", "firstName3", "firstName4", "firstName5",
                    "firstName6", "firstName7", "firstName8", "firstName9", "firstName10",
                },
                {
                    "lastName1", "lastName2", "lastName3", "lastName4", "lastName5",
                    "lastName6", "lastName7", "lastName8", "lastName9", "lastName10"
                },
                {
                    "firstFemaleName1", "firstFemaleName2", "firstFemaleName3", "firstFemaleName4", "firstFemaleName5",
                    "firstFemaleName6", "firstFemaleName7", "firstFemaleName8", "firstFemaleName9", "firstFemaleName10"
                },
                {
                    "lastFemaleName1", "lastFemaleName2", "lastFemaleName3", "lastFemaleName4", "lastFemaleName5",
                    "lastFemaleName6", "lastFemaleName7", "lastFemaleName8", "lastFemaleName9", "lastFemaleName10"
                }
            },
            FactionZone::Viking, {
                    {
                        "firstName1", "firstName2", "firstName3", "firstName4", "firstName5",
                        "firstName6", "firstName7", "firstName8", "firstName9", "firstName10",
                    },
                    {
                        "lastName1", "lastName2", "lastName3", "lastName4", "lastName5",
                        "lastName6", "lastName7", "lastName8", "lastName9", "lastName10"
                    },
                    {
                        "firstFemaleName1", "firstFemaleName2", "firstFemaleName3", "firstFemaleName4", "firstFemaleName5",
                        "firstFemaleName6", "firstFemaleName7", "firstFemaleName8", "firstFemaleName9", "firstFemaleName10"
                    },
                    {
                        "lastFemaleName1", "lastFemaleName2", "lastFemaleName3", "lastFemaleName4", "lastFemaleName5",
                        "lastFemaleName6", "lastFemaleName7", "lastFemaleName8", "lastFemaleName9", "lastFemaleName10"
                    }
            },
            FactionZone::Samurai, {
                    {
                        "firstName1", "firstName2", "firstName3", "firstName4", "firstName5",
                        "firstName6", "firstName7", "firstName8", "firstName9", "firstName10",
                    },
                    {
                        "lastName1", "lastName2", "lastName3", "lastName4", "lastName5",
                        "lastName6", "lastName7", "lastName8", "lastName9", "lastName10"
                    },
                    {
                        "firstFemaleName1", "firstFemaleName2", "firstFemaleName3", "firstFemaleName4", "firstFemaleName5",
                        "firstFemaleName6", "firstFemaleName7", "firstFemaleName8", "firstFemaleName9", "firstFemaleName10"
                    },
                    {
                        "lastFemaleName1", "lastFemaleName2", "lastFemaleName3", "lastFemaleName4", "lastFemaleName5",
                        "lastFemaleName6", "lastFemaleName7", "lastFemaleName8", "lastFemaleName9", "lastFemaleName10"
                    }
            },

        }
    };
    auto it = database.find(faction);
    return (it != database.end()) ? &it->second :nullptr;
}
// For the wife and the children
inline std::string GenerateName(FactionZone faction, bool bMale, bool bWithLastName = true) {
    const NameGeneratorData* data = getNameGeneratorData(faction);
    if (!data) return "Unknown";
    const auto& firsts = bMale ? data->firstMaleName : data->firstFemaleName;
    const auto& lasts = bMale ? data->lastMaleName : data->lastFemaleName;
    std::string name = firsts.empty() ? "Unknown" : firsts[SDL_rand((int)firsts.size())];
    if (bWithLastName && !lasts.empty()) name += " " + lasts[SDL_rand((int)lasts.size())];
    return name;
}

#endif //TOTALBATTLE2D_NAMEGENERATOR_H