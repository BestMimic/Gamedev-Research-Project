/// \file TextBox.h
/// \brief Interface for the turret object class CTurret.

#ifndef __L4RC_GAME_TextBox_H__
#define __L4RC_GAME_TextBox_H__

#include "Object.h"

/// \brief The turret object. 
///
/// CTextBox is the abstract representation of a turret object.

class CTextBox : public CObject {
protected:
    void RotateTowards(const Vector2&); ///< Swivel towards position.
    virtual void CollisionResponse(const Vector2&, float,
        CObject* = nullptr); ///< Collision response.

public:
    CTextBox(const Vector2& p); ///< Constructor.
    virtual void move(); ///< Move turret.

    void ScrollUp();
    void ScrollDown();
    void ScrollLeft();
    void ScrollRight();
    void Select();
    void Talk();
    void Check();
    void Command();
    void Kill();

    int Gettalk();
    int Getcommand();
    bool Getkill();
    bool Getcheck();
    bool Getfren();

    void Setcheck();

    bool isUp = true;
    bool isLeft = true;
    int talk = 0;
    int command = 0;
    bool kill = false;
    bool check = false;
    bool fren = false;

    int menu = 0;
}; //CTextBox

#endif //__L4RC_GAME_TEXTBOX_H__