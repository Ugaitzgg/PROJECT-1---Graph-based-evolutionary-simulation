// ---------------------------------------------------------------------------
// Project Name		:	4. Animation and State Machines
// File Name		:	GameStates.h
// Author			:	Thomas Komair
// Purpose			:	Declaration of all game states in the project. 
// ---------------------------------------------------------------------------
#pragma once // only include once when compiling

enum GameStates {
	GS_MY_DEMO,
};

namespace gsMyDemo		{ void Load(); 	void Init(); 	void Update(); 	void Render(); 	void Free(); void Unload(); }
