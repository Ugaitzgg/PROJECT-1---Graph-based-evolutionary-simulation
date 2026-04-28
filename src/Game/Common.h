#pragma once

// ----------------------------------------------------------------------------
void GameFlow();

// ----------------------------------------------------------------------------
#pragma region// ASSIGNMENT 2


// Simple model class
struct Model
{
	Vector2*	mVertexArray;
	unsigned			mVertexCount;
	Model() : mVertexArray(0), mVertexCount(0)
	{}
};

// creates a quad in the given model
void MakeQuad(Model * model);
void MakeCircle(Model * model);

// copy a model
void CopyModel(Model * srcModel, Model * dstModel);

// Draws a model in the given color
void DrawModel(Model *  model, unsigned color);

// Transform inVertices by transform and stores the result in outVertices. Both arrays are assumed to be of size count
void TransformModel(Model * inModel, Model * outModel, const Transform2D & transform);

// frees the vertex memory of a given quad
void FreeModel(Model * model);

#pragma endregion
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
#pragma region// ASSIGNMENT 3

// 3.2
void RenderControls();

// 3.3
struct PhysicGameObject;
PhysicGameObject * CreateRandBoxWithMass(float mass);
PhysicGameObject * CreateRandCircleWithMass(float mass);
void MakeRandomLevel();

// debug rendering configuration
extern bool gRunPhysics;
extern bool gDrawAABBs;
extern bool gDrawShapes;
extern bool gDrawMotions;
void SetDrawDebug();


#pragma endregion
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
#pragma region // ASSIGNMENT 4

// Simple object manager api to handle the different actors
struct Actor;
void ActorMgr_AddActor(Actor * actor);
void ActorMgr_FreeActor(Actor * actor);
void ActorMgr_FreeAllActors();
void ActorMgr_InitializeActors();
void ActorMgr_UpdateActors();
void ActorMgr_RenderActors(AEMtx33 * camMtx);
Actor * ActorMgr_GetActorByName(const std::string & name);
void    ActorMgr_RenderActors(AEMtx33 * camMtx);
void    ActorMgr_ShowDebugger();

#pragma endregion
// ----------------------------------------------------------------------------