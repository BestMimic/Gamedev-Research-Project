/// \file TextBox.h
/// \brief Interface for the turret object class CTurret.

#ifndef __L4RC_GAME_BallDialogueBox_H__
#define __L4RC_GAME_BallDialogueBox_H__

#include "Object.h"

/// \brief The turret object. 
///
/// CDialogueBox is the abstract representation of a turret object.

class CBallDialogueBox : public CObject {
protected:
    void RotateTowards(const Vector2&); ///< Swivel towards position.
    virtual void CollisionResponse(const Vector2&, float,
        CObject* = nullptr); ///< Collision response.

public:
    CBallDialogueBox(const Vector2& p); ///< Constructor.
    virtual void move(); ///< Move turret.

    void Select();
    virtual void Talk(int talk);
    virtual void Check();
    virtual void Command(int talk);
    virtual void Kill();
    void Close();

    bool isUp = true;
    bool isLeft = true;
    //int talk = 0;
    //int command = 0;
    bool kill = false;

    int menu = 0;
}; //CBallDialogueBox

#endif //__L4RC_GAME_BALLDIALOGUEBOX_H__