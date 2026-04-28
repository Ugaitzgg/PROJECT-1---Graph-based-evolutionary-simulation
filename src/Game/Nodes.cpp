#include "Nodes.h"
#include <AEEngine.h>
#include <Engine/Engine.h>
#include <Engine/Utils/MeshCreation.h>

#include "Common.h"

std::vector<Node*> Node::mAllNodes;
std::vector<Node*> Node::AdjacencyList;
std::list<Actor*>& ActorMgr_AllActors();

// Constructor
Node::Node()
{
}

// Destructor
Node::~Node()
{
}

void Node::ConnectNodes(int a, int b)
{
	// Sanity check
	if (a < 0 || b < 0 || a >= (int)AdjacencyList.size() || b >= (int)AdjacencyList.size())
		return;

	// Create two nodes with values of the list
	Node* pNode1 = mAllNodes[a];
	Node* pNode2 = mAllNodes[b];

	// Set the nodes as neighbors
	pNode1->AddNode(pNode2);
	pNode2->AddNode(pNode1);
}

void Node::Initialize()
{
	this->mpMesh = MakeAECircle(50, AE_COLORS_BLUE);
	mAllNodes.push_back(this); // Push all nodes
}

void Node::Update()
{
}

void Node::Render(AEMtx33* camMtx)
{
	Actor::Render(camMtx);

	// Go through all nodes and draw lines between them
	for (Node* pNode : mAllNodes)
	{
		if (pNode != NULL)
			AEGfxLine(this->mTransform.mPosition.x, this->mTransform.mPosition.y, 0, AE_COLORS_GREEN, pNode->mTransform.mPosition.x, pNode->mTransform.mPosition.y, 0, AE_COLORS_GREEN);
	}
}
