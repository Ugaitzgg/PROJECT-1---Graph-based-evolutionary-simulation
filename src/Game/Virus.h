#pragma once
#include "..\\Engine\\AI\\Actor.h"


class Virus : public Actor
{
	public:
		
		//Constructor
		Virus();

		// Destructor
		~Virus();

		void Initialize() override;
		void Update() override;
		void Render(AEMtx33* camMtx) override;



	private:
		std::vector<Virus*> AllVirus;


};