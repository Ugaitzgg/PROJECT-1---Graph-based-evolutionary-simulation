// ---------------------------------------------------------------------------
// Project Name		:	Alpha Engine
// File Name		:	Main.cpp
// Author			:	Thomas Komair
// Creation Date	:	2013/04/26
// Purpose			:	The entry point of the progrma
// History			:
// ---------------------------------------------------------------------------
#include <AEEngine.h>
#include "Engine\Engine.h"
#include "Demos\GameStates.h"

int main()
{
    // Initialize the alpha engine
    if (AESysInit("Assignment 4", 1280, 720) == false)
    {
        return 0;
    }

    // Add a game state to the game state manager
    {
		// custom AI demo
		AEGameStateMgrAdd(
			GS_MY_DEMO,
			gsMyDemo::Load,
			gsMyDemo::Init,
			gsMyDemo::Update,
			gsMyDemo::Render,
			gsMyDemo::Free,
            gsMyDemo::Unload);
    }

    // Initialize the game state manager
    AEGameStateMgrInit(GS_MY_DEMO);

    // Initialize the collision system
    PhysicSystemInit();

    // Game Loop
    AESysGameLoop();

    // shutdown the collision system
    PhysicSystemShutdown();

    AESysExit();

    return 0;
}