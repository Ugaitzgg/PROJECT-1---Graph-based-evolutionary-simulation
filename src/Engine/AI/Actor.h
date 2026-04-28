/******************************************************************************/
/*!
\file   Actor.h
\author Thomas Komair
\par    Assignment: 04.1 State Machines
\brief
    Simple GameObject structure that supports state machines.

*/
/******************************************************************************/
#pragma once

#include <vector>
#include <string>
#include <Engine/Physics/RigidBody.h>
#include <Engine/AI/StateMachine.h>

// Forward declarations
struct AEGfxTexture;
struct AEGfxTriList;
struct AEMtx33;

/******************************************************************************/
/*!
\class Actor
\brief
    Simple GameObject structure that supports state machines.
\details
    Feel free to use this structure in your demos.
*/
/******************************************************************************/
struct Actor
{
    // name
    std::string mName;

    // World transform of the actor
    Transform2D mTransform;

    // Graphics data structures
    AEGfxTexture * mpTexture = nullptr;
    AEGfxTriList * mpMesh    = nullptr;
    unsigned int   mModColor = 0xFFFFFFFF;

    //! Use a vector to support concurrent state machine
    std::vector<StateMachine> mBrain;

    //! Adds one state machine to be used by default.
    Actor();

    //! Destructor. Frees the mesh and texture if they exist.
    virtual ~Actor();

    //! BrainUpdate
    //! This is where we update the state machines, one at a time.
    //! This function is not virtual
    void BrainUpdate();

    //! Initialize function. This is called once at the start of the scene
    virtual void Initialize() {}

    //! Update meant to be called every frame. 
	//! By default it calls BrainUpdate() only
    virtual void Update();

    //! Renders the actor and debug renders all state machines.
    virtual void Render(AEMtx33 * camMtx);
};