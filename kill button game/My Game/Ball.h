/// \file Ball.h
/// \brief Interface for the turret object class CTurret.

#ifndef __L4RC_GAME_BALL_H__
#define __L4RC_GAME_BALL_H__

#include "Object.h"

/// \brief The ball object. 
///
/// CBall is the abstract representation of a turret object.

class CBall : public CObject {
protected:
    void RotateTowards(const Vector2&); ///< Swivel towards position.
    virtual void CollisionResponse(const Vector2&, float,
        CObject* = nullptr); ///< Collision response.

public:
    CBall(const Vector2& p); ///< Constructor.
    virtual void move(); ///< Move turret.
}; //CBullet

#endif //__L4RC_GAME_BALL_H__