#ifndef PHYSICSSYSTEM_H_
#define PHYSICSSYSTEM_H_
// ---------------------------------------------------------------------------
#include "../Math/MyMath.h" // Contact Structure
#include "RigidBody.h"          // Collision shape enum

struct Ray;
struct PhysicGameObject;

// @PROVIDED - System Functions
void PhysicSystemInit();
void PhysicSystemUpdate();
void PhysicSystemShutdown();

// @PROVIDED - Rigid Body Management
// Add/Remove bodies to the system. The system doesn't support changing a body's dynamic state at run-time.
void AddPhysicsObject(PhysicGameObject * obj, bool is_dynamic);
void RemovePhysicsObject(PhysicGameObject * obj);
void RemoveAllPhysicsObjects();

// List Getters (note that those return copies of the internal lists. That's by design). 
std::list<PhysicGameObject *> GetStaticBodies();
std::list<PhysicGameObject *> GetDynamicBodies();

// Debug Statistcits - returns the number of collisions this frame
unsigned PhysicSystemGetCollisionsThisFrame();

// @TODO - General 

// Collision iteration count — controls how many penetration-resolution passes
// PhysicSystemCollideAllBodies performs each frame. Higher values are more stable
// but more expensive. Must be >= 1.
void     PhysicSystemSetCollisionIterations(unsigned count);
unsigned PhysicSystemGetCollisionIterations();

// Global gravity accessor functions.
// GetGlobalGravity returns the current gravity vector applied to all dynamic bodies.
// SetGlobalGravity updates the gravity vector (typically (0, -9.8) or similar).
Vector2 GetGlobalGravity();
void    SetGlobalGravity(Vector2 gravity);

// @TODO - Simulation Functions Called during PhysicsSystemUpdate

// PhysicSystemIntegrateBodies applies forces and updates positions/velocities of all dynamic bodies.
void PhysicSystemIntegrateBodies(float timeStep);

// PhysicSystemCollideAllBodies detects and resolves collisions between all bodies.
void PhysicSystemCollideAllBodies();

// PhysicsSystemCheckCollision tests for collision between two specific objects and outputs contact info.
// It calls the appropriate collision function from Math/Collisions.h insuring that the contact is 
// ALWAYS directed from obj1 to obj2. 
bool PhysicsSystemCheckCollision(PhysicGameObject * obj1, PhysicGameObject * obj2, Contact * ct);


// @TODO
// Contact resolution — called internally by PhysicSystemCollideAllBodies.
// body1 is always the contact viewer (normal points from body1 to body2).
// ResolveContactPenetration separates interpenetrating bodies along the contact normal.
// ResolveContactVelocity applies impulses to resolve relative velocity at contact point.
void ResolveContactPenetration(RigidBody * body1, RigidBody * body2, Contact * contact);
void ResolveContactVelocity(RigidBody * body1, RigidBody * body2, Contact * contact);

// @PROVIDED
// structure to hold the result of a raycast hit in the functions below
struct RaycastResult
{
    // typedef for less writing.
    typedef std::list<RaycastResult> LIST;

    RigidBody * mBody;        // body that the ray hit
    float       mImpactTime;  // t returned by the raycast test
    Vector2     mImpactPoint; // point of impact.

    // custom < operator for sorting by time.
    bool operator<(const RaycastResult & rhs) const
    {
        return mImpactTime < rhs.mImpactTime;
    }
};

// @TODO
// Ray casting - performs raycasting on either only statics or dynamics or both.
// For each function:
//  - Iterate through bodies and test the ray against it based on its shape using
//   the functions in Raycast.h from the previous assignment.
// - If the raycast test returns a positive value, then add a RayCastResult
// to the struct (outList.push_back())
float RaycastWithStatics(const Ray & ray, RaycastResult::LIST & outList);
float RaycastWithDynamics(const Ray & ray, RaycastResult::LIST & outList);
float RaycastWithAll(const Ray & ray, RaycastResult::LIST & outList);

// ---------------------------------------------------------------------------
#endif