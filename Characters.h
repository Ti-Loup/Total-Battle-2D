//
// Created by Louis-Philippe on 12/16/2026.
//

#ifndef TOTALBATTLE2D_CHARACTERS_H
#define TOTALBATTLE2D_CHARACTERS_H


//general stats
struct CharactersStats {
    //character general stats
    int age = 0;
    int influence = 0;
    int loyalty = 0;//for nobles only
    int command = 0;
    int governance = 0;
    int zeal = 0;
    //Only to Leader and Noble.
    int characterLevel = 1;
    float baseTurnExpGain = 25.f;

    //if has a estate
    int estateAmount = 0;
};

struct LeaderAndNobleTraits{


};

struct WifeTraits {
//traits desc
    const char* name;
};


//database of the different traits for the wife and the benefits/malus


#endif //TOTALBATTLE2D_CHARACTERS_H
