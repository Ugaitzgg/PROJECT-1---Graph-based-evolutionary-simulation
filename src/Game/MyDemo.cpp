#include <AEEngine.h>
#include "../Engine/Engine.h"

// Standard Libs
#include <iostream>

// Game
#include "Common.h"
#include "GameStates.h"
#include "Nodes.h"
#define MAX_NODES 20
namespace gsMyDemo
{
    //Rocket* gRocket = nullptr;
    AEGfxTriList* gpQuad = nullptr;
    AEGfxTexture* gpTexture = nullptr;

    Transform2D gCamera;

    static AEMtx33 CameraGetWorldToCam()
    {
        Matrix33 m = ToInvMatrix(&gCamera);
        AEMtx33  result;
        memcpy(&result, &m, sizeof(AEMtx33));
        return result;
    }

    static void NodeCreation()
    {
        for (int i = 0; i < MAX_NODES; i++)
        {
            Node* pNewNode = new Node();

            pNewNode->mTransform.mPosition.x = (float)(rand() % 800 - 400);
            pNewNode->mTransform.mPosition.y = (float)(rand() % 600 - 300);
            pNewNode->Initialize();
            ActorMgr_AddActor(pNewNode);
        }
        Node::ConnectNodes(0, 1);
        Node::ConnectNodes(1, 2);
    }

    void Load()
    {
    }

    void Init()
    {
        NodeCreation();
        gCamera = { {0.0f, 0.0f}, {3.0f, 3.0f}, 0.0f };
    }

    void Update()
    {
    }

    void Render()
    {
        AEMtx33 camMtx = CameraGetWorldToCam();

        ActorMgr_RenderActors(&camMtx);

        for (const auto& dyn : GetDynamicBodies())
            PhysicsGameObjectRender(dyn, &camMtx);
        for (const auto& stat : GetStaticBodies())
            PhysicsGameObjectRender(stat, &camMtx);
    }

    void Free()
    {
        //gRocket = nullptr; // owned and freed by ActorMgr
        RemoveAllPhysicsObjects();
        ActorMgr_FreeAllActors();
    }
    void Unload()
    {
    }
}