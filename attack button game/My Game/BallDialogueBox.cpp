/// \file DialogueBox.cpp
/// \brief Code for the turret object class CTurret.

#include "BallDialogueBox.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include "Player.h"
#include "Helpers.h"


/// Create and initialize a turret object given its position.
/// \param p Position of turret.

CBallDialogueBox::CBallDialogueBox(const Vector2& p) : CObject(eSprite::BallIntro, p) {
    m_bStatic = true; //text boxes are static
    menu = 0;
    this->m_fXScale *= 0.85f;
    this->m_fYScale *= 0.85f;
    kill = false;
    //m_bDead = true; <----USE THIS TO CLOSE THE DIALOGUE BOX!!!
} //constructor

/// Rotate the turret and fire the gun at at the closest available target if
/// there is one, and rotate the turret at a constant speed otherwise.

void CBallDialogueBox::Close() {
    m_bDead = true;
}

void CBallDialogueBox::move() {

} //move

// 0 1
// 3 2

// 0 1
// 3 2

void CBallDialogueBox::Talk(int talk) {
    switch(talk) {
    case 1: m_nSpriteIndex = (UINT)eSprite::BDtalk1; break;
    case 2: m_nSpriteIndex = (UINT)eSprite::BDtalk2; break;
    case 3: m_nSpriteIndex = (UINT)eSprite::BDtalk3; break;
    }
}

void CBallDialogueBox::Check() {

}

void CBallDialogueBox::Command(int command) {
    if (command > 0) {
        m_nSpriteIndex = (UINT)eSprite::BDcommand1;
    }

}

void CBallDialogueBox::Kill() {
    kill = true;
    m_nSpriteIndex = (UINT)eSprite::BallKill;
    m_pAudio->play(eSound::Clang);
}

//void CBallDialogueBox::Select() {
//    switch (menu) {
//    case 0: Talk(); break;
//    case 1: Check(); break;
//    case 2: Kill(); break;
//    case 3: Command(); break;
//    }
//}

/// Rotate the turrent towards a target point and file the gun if it is facing
/// sufficiently close to it.
/// \param pos Target point.

void CBallDialogueBox::RotateTowards(const Vector2& pos) {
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

void CBallDialogueBox::CollisionResponse(const Vector2& norm, float d, CObject* pObj) {
    if (pObj && pObj->isBullet())
        m_pAudio->play(eSound::Clang);
} //CollisionResponse
