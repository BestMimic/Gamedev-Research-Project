/// \file TextBox.cpp
/// \brief Code for the turret object class CTurret.

#include "TextBox.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include "Player.h"
#include "Helpers.h"


/// Create and initialize a turret object given its position.
/// \param p Position of turret.

CTextBox::CTextBox(const Vector2& p) : CObject(eSprite::TextBox, p) {
    m_bStatic = true; //text boxes are static
    menu = 0;
    this->m_fXScale *= 0.85f;
    this->m_fYScale *= 0.85f;
    kill = false;
} //constructor

/// Rotate the turret and fire the gun at at the closest available target if
/// there is one, and rotate the turret at a constant speed otherwise.

void CTextBox::move() {
    
} //move

// 0 1
// 3 2

void CTextBox::ScrollUp() {
    if (isLeft) {
        if (isUp) {
            menu = 3;
            isUp = false;
        }
        else {
            menu = 0;
            isUp = true;
        }
    }
    else {
        if (isUp) {
            menu = 2;
            isUp = false;
        }
        else {
            menu = 1;
            isUp = true;
        }
    }
}

void CTextBox::ScrollDown() {
    if (isLeft) {
        if (isUp) {
            menu = 3;
            isUp = false;
        }
        else {
            menu = 0;
            isUp = true;
        }
    }
    else {
        if (isUp) {
            menu = 2;
            isUp = false;
        }
        else {
            menu = 1;
            isUp = true;
        }
    }
}

void CTextBox::ScrollLeft() {
    if (isUp) {
        if (isLeft) {
            menu = 1;
            isLeft = false;
        }
        else {
            menu = 0;
            isLeft = true;
        }
    }
    else {
        if (isLeft) {
            menu = 2;
            isLeft = false;
        }
        else {
            menu = 3;
            isLeft = true;
        }
    }
}

void CTextBox::ScrollRight() {
    if (isUp) {
        if (isLeft) {
            menu = 1;
            isLeft = false;
        }
        else {
            menu = 0;
            isLeft = true;
        }
    }
    else {
        if (isLeft) {
            menu = 2;
            isLeft = false;
        }
        else {
            menu = 3;
            isLeft = true;
        }
    }
}

// 0 1
// 3 2

void CTextBox::Talk() {
    talk++;
    m_pAudio->play(eSound::Clang);
}

void CTextBox::Check() {
    check = true;
}

void CTextBox::Command() {
    command++;
}

void CTextBox::Kill() {
    kill = true;
    //m_pAudio->play(eSound::Clang);
    m_pAudio->play(eSound::Start);
}

void CTextBox::Select() {
    switch (menu) {
    case 0: Talk(); break;
    case 1: Check(); break;
    case 2: Kill(); break;
    case 3: Command(); break;
    }
}

int CTextBox::Gettalk() {
    return talk;
}

int CTextBox::Getcommand() {
    return command;
}

bool CTextBox::Getkill() {
    return kill;
}

bool CTextBox::Getcheck() {
    return check;
}

bool CTextBox::Getfren() {
    return fren;
}

void CTextBox::Setcheck() {
    check = false;
}

/// Rotate the turrent towards a target point and file the gun if it is facing
/// sufficiently close to it.
/// \param pos Target point.

void CTextBox::RotateTowards(const Vector2& pos) {
    const Vector2 v = pos - m_vPos; //vector from target to turret
    const float theta = atan2f(v.y, v.x); //orientation of that vector
    float diff = m_fRoll - theta; //difference with turret orientation
    NormalizeAngle(diff); //normalize to [-pi, pi]

    //set rotation speed from diff

    const float fAngleDelta = 0.05f; //allowable angle discrepancy
    const float fTrackingSpeed = 2.0f; //rotation speed when tracking

    if (diff > fAngleDelta)m_fRotSpeed = -fTrackingSpeed; //clockwise
    else if (diff < -fAngleDelta)m_fRotSpeed = fTrackingSpeed; //counterclockwise
    else m_fRotSpeed = 0; //stop rotating

    //fire gun if pointing approximately towards target

    if (fabsf(diff) < fAngleDelta && m_pGunFireEvent->Triggered())
        m_pObjectManager->FireGun(this, eSprite::Bullet2);
} //RotateTowards

/// Response to collision. If colliding with an object, play a sound.
/// \param norm Collision normal.
/// \param d Overlap distance.
/// \param pObj Pointer to object being collided with (defaults to `nullptr`,
/// which means collision with a wall).

void CTextBox::CollisionResponse(const Vector2& norm, float d, CObject* pObj) {
    if (pObj && pObj->isBullet())
        m_pAudio->play(eSound::Clang);
} //CollisionResponse
