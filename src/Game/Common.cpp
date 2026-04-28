#include <AEEngine.h>
#include <imgui/imgui.h>
#include <Engine/Engine.h>
#include "Common.h"
#include <cstdlib>
#include "GameStates.h"
#include <sstream>
// ----------------------------------------------------------------------------
#pragma region // ASSIGNMENT 2
void MakeQuad(Model * model)
{
    if (model->mVertexArray)
        free(model->mVertexArray);

    model->mVertexCount = 8;
    model->mVertexArray = (Vector2 *)malloc(sizeof(Vector2) * model->mVertexCount);

    // temp
    float h = 0.5f;

    // left side
    model->mVertexArray[0] = {-h, h};
    model->mVertexArray[1] = {-h, -h};

    // bottom side
    model->mVertexArray[2] = {-h, -h};
    model->mVertexArray[3] = {h, -h};

    // right side
    model->mVertexArray[4] = {h, -h};
    model->mVertexArray[5] = {h, h};

    // top side
    model->mVertexArray[6] = {-h, h};
    model->mVertexArray[7] = {h, h};
}
void MakeCircle(Model * model)
{
    if (model->mVertexArray)
        free(model->mVertexArray);

    // allocate memory for the vertices
    const unsigned precision = 20;
    model->mVertexCount      = precision * 2;
    model->mVertexArray      = (Vector2 *)malloc(sizeof(Vector2) * model->mVertexCount);

    // generate circle model
    float angle        = 0.0f;
    float angle_offset = TWO_PI / (float)precision;
    float hrad         = .5f;
    int   i            = 0;
    while (angle < TWO_PI)
    {
        float p0x = AECos(angle) * hrad;
        float p0y = AESin(angle) * hrad;
        angle += angle_offset;
        float p1x = AECos(angle) * hrad;
        float p1y = AESin(angle) * hrad;

        model->mVertexArray[i].x   = p0x;
        model->mVertexArray[i++].y = p0y;
        model->mVertexArray[i].x   = p1x;
        model->mVertexArray[i++].y = p1y;
    }
}

void CopyModel(Model * srcModel, Model * dstModel)
{
    // free any previously allocated array
    if (dstModel->mVertexArray)
        free(dstModel->mVertexArray);

    // store the vertex count
    dstModel->mVertexCount = srcModel->mVertexCount;

    // allocate new vertex array into destination
    dstModel->mVertexArray = (Vector2 *)malloc(sizeof(Vector2) * dstModel->mVertexCount);

    // copy the memory in one shot
    memcpy(dstModel->mVertexArray, srcModel->mVertexArray, sizeof(Vector2) * srcModel->mVertexCount);
}
void DrawModel(Model * model, unsigned color)
{
    AEGfxSetTransform(&AEMtx33::Identity());
    for (unsigned i = 0; i < model->mVertexCount; ++i)
    {
        // use pointers to reference the vector
        Vector2 *p0, *p1;

        if (i == model->mVertexCount - 1)
        {
            p0 = model->mVertexArray + i; // last vertex
            p1 = model->mVertexArray;     // first vertex
        }
        else
        {
            p0 = model->mVertexArray + i;     // current vertex
            p1 = model->mVertexArray + i + 1; // next vertex
        }
        AEGfxLine(p0->x, p0->y, 0.0f, color, p1->x, p1->y, 0.0f, color);
    }
    AEGfxFlush();
}
void TransformModel(Model * inModel, Model * outModel, const Transform2D & transform)
{
    for (unsigned i = 0; i < inModel->mVertexCount; ++i)
    {
        outModel->mVertexArray[i] = ToMatrix(&transform) * inModel->mVertexArray[i];
    }
}

void FreeModel(Model * model)
{
    if (model && model->mVertexArray)
    {
        free(model->mVertexArray);
        model->mVertexArray = 0;
    }
}

#pragma endregion

// ----------------------------------------------------------------------------
#pragma region ASSIGNMENT 3.2
void           RenderControls()
{
    char buffer[1 << 12];
    if (AEInputKeyPressed(AE_KEY_TAB))
    {
        sprintf_s(buffer, "- - - - - - - - - - - - - - - - CONTROLS (TAB) - - - - - - - - - - - - - - - -\n\
Left-click & drag to define ray\n\
C: Toggle cut-off");
    }
    else
    {
        sprintf_s(buffer, "- - - - - - - - - - - - - - - - CONTROLS (TAB) - - - - - - - - - - - - - - - -\n");
    }
    AEGfxPrint(5, 5, 0xFF000000, buffer);
}

#pragma endregion

// ----------------------------------------------------------------------------
#pragma region // ASSIGNMENT 3.3

bool gRunPhysics  = true;

void GameFlow()
{
    // Quit/Restart
    if (AEInputKeyTriggered('R') && AEInputKeyPressed(AE_KEY_CTRL))
        AESetGameStateNext(AE_GS_RESTART);
    if (AEInputKeyTriggered(VK_F4) && AEInputKeyPressed(AE_KEY_ALT))
        AESetGameStateNext(AE_GS_QUIT);

    // Changing the states
    if (AEInputKeyTriggered('1') && AEInputKeyPressed(AE_KEY_CTRL))
        AESetGameStateNext(GS_MY_DEMO);
    
    if (AEInputKeyTriggered('P'))
        gRunPhysics = !gRunPhysics;

    if (gRunPhysics)
        PhysicSystemUpdate();
}

PhysicGameObject * CreateRandBoxWithMass(float mass)
{
    PhysicGameObject * phxObj   = new PhysicGameObject();
    phxObj->mCollider            = Collider {CSHAPE_OBB};
    phxObj->mRigidbody.mTransform = Transform2D {{AERandFloat(-300, 300), -AERandFloat(0, 200)},
                                               {AERandFloat(20, 50), AERandFloat(20, 50)},
                                                AERandFloat(0, TWO_PI)};
    phxObj->mRigidbody.mInvMass   = FLOAT_ZERO(mass) ? 0.0f : 1.0f / mass;
    phxObj->mRigidbody.mRestitution = AERandFloat(0.5f, 0.95f);
    phxObj->mColor = 0xFFFFFFFF;

    // add to the collision system
    AddPhysicsObject(phxObj, !FLOAT_ZERO(mass));

    return phxObj;
}
PhysicGameObject * CreateRandCircleWithMass(float mass)
{
    float radius = AERandFloat(20, 60);

    PhysicGameObject * phxObj   = new PhysicGameObject();
    phxObj->mCollider            = Collider {CSHAPE_CIRCLE};
    phxObj->mRigidbody.mTransform = Transform2D {{AERandFloat(-300, 300), -AERandFloat(0, 200)},
                                               {radius, radius},
                                               0.0f};
    phxObj->mRigidbody.mInvMass   = FLOAT_ZERO(mass) ? 0.0f : 1.0f / mass;
    phxObj->mRigidbody.mRestitution = AERandFloat(0.5f, 0.95f);

    phxObj->mColor = 0xFFFFFFFF;

    AddPhysicsObject(phxObj, !FLOAT_ZERO(mass));

    return phxObj;
}
void MakeRandomLevel()
{
    //  create a static rigid body and add to the collision system

    float posX = -500;
    for (unsigned i = 0; i < 100; ++i)
    {
        PhysicGameObject * phxObj = NULL;
        if (rand() % 2)
            phxObj = CreateRandBoxWithMass(0);
        else
            phxObj = CreateRandCircleWithMass(0);

        phxObj->mRigidbody.mTransform.mPosition = AEVec2(posX, AERandFloat(-100, 100));
        if (i == 0)
            phxObj->mRigidbody.mTransform.mPosition = AEVec2(posX, -100);

        phxObj->mRigidbody.mTransform.mScale       = AEVec2(AERandFloat(30, 150), 50);
        phxObj->mRigidbody.mTransform.mOrientation = AERandFloat(-PI / 5, PI / 5);
        phxObj->mColor                           = 0xFF000000;

        posX += phxObj->mRigidbody.mTransform.mScale.x / 2 + AERandFloat(30, 150);
    }
}

#pragma endregion


// ----------------------------------------------------------------------------
#pragma region // ASSIGNMENT 4

// Simple object manager api to handle the different actors
std::list<Actor *> ActorMgr_ActorList;
namespace SMDebugger
{
    Actor *         selected = nullptr;
    ImGuiTextFilter selectFilter;
    bool            visible = true;
} // namespace SMDebugger

void ActorMgr_AddActor(Actor * actor){
	// remove first to avoid duplicates
    ActorMgr_ActorList.remove(actor);
	// add to list
    ActorMgr_ActorList.push_back(actor);
}
// ! this will delet the actor, so be careful with dangling pointers
void ActorMgr_FreeActor(Actor * actor)
{
	for (auto a : ActorMgr_ActorList)
	{
        if (a == actor)
        {
            if (a == SMDebugger::selected)
                SMDebugger::selected = nullptr;
            ActorMgr_ActorList.remove(actor);
            delete a;
            return;
		}
	}
}
void ActorMgr_FreeAllActors(){
    while (ActorMgr_ActorList.size())
    {
        delete ActorMgr_ActorList.back();
        ActorMgr_ActorList.pop_back();
	}
    SMDebugger::selected = nullptr;
}
void ActorMgr_InitializeActors()
{
    for (auto a : ActorMgr_ActorList)
        a->Initialize();
}
void ActorMgr_UpdateActors(){
    for (auto a : ActorMgr_ActorList)
        a->Update();

    ActorMgr_ShowDebugger();
}
void ActorMgr_RenderActors(AEMtx33 * camMtx) {

	for (auto a : ActorMgr_ActorList)
        a->Render(camMtx);
}

Actor * ActorMgr_GetActorByName(const std::string & name)
{
    for (auto a : ActorMgr_ActorList)
	{
        if (a->mName == name)
            return a;
    }
    return nullptr;
}
void ShowState(State * state)
{
    using namespace SMDebugger;
    bool isCurrState = state == state->mOwnerStateMachine->mCurrentState;
    bool isInitState = state == state->mOwnerStateMachine->mInitialState;

    // modify name to reflect if it's initial state
    std::string tmpStr = state->mName;
    if (isInitState)
        tmpStr = std::string("(*)") + tmpStr;

    if (isCurrState)
    {
        std::ostringstream out;
        out.precision(2);
        out << " (" << state->mTimeInState << "s)";
        tmpStr += out.str();
    }

    // set if it's open
    ImGui::SetNextItemOpen(true);

    // determine color (red if current state)
    ImVec4 color = isCurrState ? ImVec4(1, 0, 0, 1) : ImGui::GetStyle().Colors[ImGuiCol_Text];
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    bool opened = ImGui::TreeNode(tmpStr.c_str());
    ImGui::PopStyleColor(); // remove the color

    // if the node is opened
    if (opened)
    {
        // if it's a super state, show the sub-states
        if (auto superState = dynamic_cast<SuperState *>(state))
        {
            for (auto substate : superState->mInternalStateMachine.mStates)
            {
                ShowState(substate);
            }
        }
        ImGui::TreePop();
    }
}
void ActorMgr_ShowDebugger()
{
    using namespace SMDebugger;
    if (AEInputKeyTriggered(VK_F8))
        visible = !visible;

    if (!visible)
        return;

     if (ImGui::Begin("State Machine Debugger"))
    {
         if (ImGui::CollapsingHeader("Select Actor", ImGuiTreeNodeFlags_DefaultOpen))
         {
             ImGui::TextWrapped("Type the name of the object to filter the list below.\nClick on an object below to show its state machines.\nIf the list is empty, make sure to add your actors to the object manager.");
             ImGui::Separator();
             selectFilter.Draw("Search Object");
             ImGui::BeginChildFrame(123, ImVec2(0, 100));
             for (auto act : ActorMgr_ActorList)
             {
                ImGui::Separator();
                if (selectFilter.PassFilter(act->mName.c_str()))
                {
                    if (ImGui::Selectable(act->mName.c_str()))
                    {
                        selected = act;
                        break;
                    }
                }
             }
             ImGui::EndChildFrame();
         }
         if (selected)
         {
             ImGui::Separator();
             ImGui::SetNextItemOpen(true);
             std::string headerName = selected->mName + "'s State Machines";
             ImGui::CollapsingHeader(headerName.c_str());

            // show all state machines fo the brain
            for (unsigned i = 0; i < selected->mBrain.size(); ++i)
            {
                StateMachine & sm     = selected->mBrain[i];
                std::string    smName = std::string("State Machine ") + std::to_string(i);
                ImGui::SetNextItemOpen(true);
                if (ImGui::TreeNode(smName.c_str()))
                {

                    // show every states in a tree node
                    for (auto state : sm.mStates)
                        ShowState(state);

                    // pop sm node
                    ImGui::TreePop();
                }
            }
        }
    }
     ImGui::End();
}

// Returns the list with all actors
std::list<Actor*>& ActorMgr_AllActors()
{
    return ActorMgr_ActorList;
}


#pragma endregion
// ----------------------------------------------------------------------------