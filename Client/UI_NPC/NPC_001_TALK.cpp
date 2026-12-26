#include "H01_Platform.h"
#include "H07_GUI.h"


#pragma region NPC001
//talk menu
void NPCUI::Init_001( void )
{
    int i;

    if ( nSpeechIndex != 5 )
    {
        for ( i = 0; i < 5 && nSpeechNum[i]; ++i )
            ;
        if ( i == 5 )
        {
            nSpeechIndex = 5;
        }
        else
        {
            do
                nSpeechIndex = rand() % 5;
            while ( nSpeechNum[nSpeechIndex] );
            nSpeechNum[nSpeechIndex] = 1;
        }
    }
}

void NPCUI::LButtonDown_001( int mX, int mY )
{
}

void NPCUI::LButtonUp_001( int mX, int mY )
{
}

void NPCUI::Draw_001( int mX, int mY )
{
}

void NPCUI::DrawForRollover_001( int mX, int mY )
{
}

#pragma endregion NPC001
