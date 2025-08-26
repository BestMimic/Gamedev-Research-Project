/// \file GameDefines.h
/// \brief Game specific defines.

#ifndef __L4RC_GAME_GAMEDEFINES_H__
#define __L4RC_GAME_GAMEDEFINES_H__

#include "Defines.h"

/// \brief Sprite enumerated type.
///
/// An enumerated type for the sprites, which will be cast to an unsigned
/// integer and used for the index of the corresponding texture in graphics
/// memory. `Size` must be last.

enum class eSprite: UINT{
  Background, Bullet, Bullet2, Player, Turret, Smoke, Spark, Aqua, Ball, Green, Rucks, TextBox, BadEnd, BallIntro, BallKill, BD1, BDcommand1, BDtalk1, BDtalk2, BDtalk3, Death, GD1, GDcommand1, GDintro, GDkill, GDtalk1, GoodEnd, Intro, RD1, RDcommand1, RDcommand2, RDkill, RDtalk1, RDtalk2, RDtalk3, RDtalk4, RucksIntro, Arrow,
  Size  //MUST BE LAST
}; //eSprite

/// \brief Sound enumerated type.
///
/// An enumerated type for the sounds, which will be cast to an unsigned
/// integer and used for the index of the corresponding sample. `Size` must 
/// be last.

enum class eSound: UINT{
  Clang, Grunt, Gun, Ricochet, Start,
  Size  //MUST BE LAST
}; //eSound

enum class eGameState {
    Talking, Playing, Waiting
}; //eGameState

#endif //__L4RC_GAME_GAMEDEFINES_H__
