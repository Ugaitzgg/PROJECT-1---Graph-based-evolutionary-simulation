#pragma once

#include "..\Math\MyMath.h"

enum ECollisionShape
{
    CSHAPE_AABB      = 1, // 001
    CSHAPE_CIRCLE    = 2, // 010
    CSHAPE_OBB       = 4, // 100
    CSHAPE_INDEX_MAX = (CSHAPE_OBB | CSHAPE_CIRCLE) + 1
};

// Forward declarations
struct RigidBody;
struct Collider;
struct PhysicGameObject;

//! 
//! \struct Collider
//! \brief  Structure to hold collision data for a body. This is used by the physics system to determine how to collide this body with others.
struct Collider
{
    // collision data
    ECollisionShape mCollisionShape = CSHAPE_AABB; // Collision shape, default - CSHAPE_AABB
    bool            mbIsGhost       = false;       // If true, body will detect collision, but will not resolve.
};

//!
//! \struct RigidBody
//! \brief  Structure to hold physics data for a body. This is used by the physics system to integrate the body's motion and resolve collisions.
struct RigidBody
{
    Transform2D mTransform;

    // physics data
    Vector2 mPrevPosition;         // previous frame position - can be useful for fast moving objects
    Vector2 mVelocity;             // current velocity - updated in Integrate. Can be modified by gameplay.
    Vector2 mFrameForces;          // Sum of forces acting on body this frame. Cleared after Integrate
    float   mInvMass     = 1.0f;   // Inverse Mass. Zero means body is static.
    float   mDrag        = 0.990f; // Drag to apply to velocity. Used in Integrate()
    float   mRestitution = 0.80f;   // Coefficient of restitution used when resolving collisions. See PhysicSystem
};

//!
//! \struct CollisionData
//! \brief  Structure to hold collision data for a body. This is used in the physics object to store the collisions that occured during the frame. 
//! 	   This is useful for gameplay to react to collisions (e.g. play sound, spawn particles, etc.) and also for debug rendering.
struct CollisionData
{
    PhysicGameObject * mOther; // The other body involved in the collision
    Contact            mContact; // Contact data for the collision
};
struct PhysicGameObject
{
    RigidBody mRigidbody;
    Collider  mCollider;
    std::list<CollisionData> mCollisions;
    
    // debug render
    bool     mbDrawShape  = true;
    bool     mbDrawMotion = false;
    bool     mbDrawAABB   = true;
    unsigned mColor       = 0xFFFFFFFF;
};

void PhysicsGameObjectRender(PhysicGameObject * pObj, AEMtx33 * pCamMtx = NULL);

// integrate
void RigidBodyUpdate(RigidBody * pRb, float timeStep);

// adding force
void RigidBodyAddForce(RigidBody * pRb, Vector2 force);

// apply gravity force (Fg = mg = 1/mInvMass * mGravity)
void RigidBodyAddGravityForce(RigidBody * pRb, Vector2 gravity);

// compute AABB (center + size)
void RigidBodyComputeAABB(RigidBody * pRb, ECollisionShape shape, Vector2 & outPos, Vector2 & outSize);