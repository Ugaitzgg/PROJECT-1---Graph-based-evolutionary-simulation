#pragma once

#include "..\\Engine\\AI\\Actor.h"

class Node : public Actor
{
public:

	//Constructor
	Node();

	// Destructor
	~Node();

	// Function to add nodes to list
	void AddNode(Node* pNode)
	{
		if (pNode)
			AdjacencyList.push_back(pNode);
	}

	// Function to connect nodes
	static void ConnectNodes(int a, int b);

	float InfectionLevel = 0.0f; // The infection level the node has

	void Initialize() override;
	void Update() override;
	void Render(AEMtx33* camMtx) override;

private:
	static std::vector<Node*> mAllNodes; // All nodes
	static std::vector<Node*> AdjacencyList; // The adjacency list
};