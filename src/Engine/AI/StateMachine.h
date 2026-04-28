#ifndef STATE_MACHINE_H_
#define STATE_MACHINE_H_

#include <string>

// forward declaration
struct Actor;
struct StateMachine;

//@TODO
//! \class State
//! \brief Represents a state in a state machine. This class is meant to be overwritten. 
struct State
{
	// ------------------------------------------------------------------------
	// DATA

	//! Name of the state.
	std::string mName;

	//! Pointer to the state machine that owns this state.
	StateMachine * mOwnerStateMachine;

	//! Pointer to the game object that owns the state machine.
	Actor * mActor;

	//! Specifies how long this state has been active.
	float mTimeInState;

	// ------------------------------------------------------------------------
	// METHODS

	// @TODO
	//! Sets name to specified name
	State(const std::string &name);

	// @PROVIDED
	// !Destructor. Doesn't do anything, needed for inherited classes
	virtual ~State() {}

	// @PROVIDED
	//! Default Enter method. Does nothing as it is meant to be overriden by derived classes. 
	virtual void LogicEnter(){}

	// @PROVIDED
	//! Default Exit method. Does nothing as it is meant to be overriden by derived classes. 
	virtual void LogicExit(){}

	// @PROVIDED
	//! Default Update method. Does nothing as it is meant to be overriden by derived classes. 
	virtual void LogicUpdate(){}

	// @TODO
	//! Internal version of Enter called by state machine.
	virtual void InternalEnter();

	// @TODO
	//! Internal version of Exit called by state machine.
	virtual void InternalExit();

	// @TODO
	//! Internal version of Update called by state machine.
	virtual void InternalUpdate();

	// @PROVIDED
	//! Add your debug rendering here. Will be called by the actor in the render step;
	virtual void DebugRender(AEMtx33 * camMtx) {}
};

// @TODO
//! \class StateMachine
//! \brief Represents a finite state machine used for implementing complex behaviors.
struct StateMachine
{
	// ------------------------------------------------------------------------
	// DATA

	//! State container. This class owns the memory for the states and thus should free it when destroyed. 
	std::vector<State*> mStates;

	//! Pointer to the game object that owns the state machine.
	Actor * mActor;

	//! Pointer to the current active state in the state machine. 
	State * mCurrentState;

	//! Pointer to the next active state. Same as mCurrentState unless state change is requested. 
	State * mNextState;

	//! Pointer to the initial state of the state machine. This is the active state when the state  machine is reset. 
	State * mInitialState;

	// ------------------------------------------------------------------------
	// METHODS

	// @TODO
	//! \brief	Sets all state machine variables to NULL (note: they are all pointers).
	StateMachine();

	// @TODO
	//! \brief	Sets the actor and the rest of variables to NULL (note: they are all pointers).
	StateMachine(Actor * actor);

	// @TODO
	//! Clears all the states (hint: calls Clear function below)
	~StateMachine();
	
	//
	// CONTAINER MANAGEMENT
	//

	// @TODO
	//! Adds a new state to the state machine.
	void AddState(State * state);

	// @TODO
	//! Removes a State from the state machine.
	void RemoveState(State * state);

	// @TODO
	//! Removes all the states from the state machine and sets the state pointers (current, next, initial) to NULL.
	void Clear();

	// @TODO
	//! Finds a state by name
	State* GetState(const std::string &stateName);

	// @TODO
	//! Sets the initial state to the given pointer.
	void SetInitState(State * state);

	// @TODO
	//! Sets the initial state to one state whose name matches the specified one.
	void SetInitState(const std::string &stateName);

	// @TODO
	//! Changes state to the specified state. 
	void ChangeState(State * state);

	// @TODO
	//! Changes state to the specified state by name. 
	void ChangeState(const std::string &stateName);

	// @TODO
	//! Update of the state machine. Meant to be called every frame.
	void Update();

	// @TODO
	//! Resets the state machine. 
	void Reset();
};

//@TODO
//! \class SuperState
//! \brief A special type of state that also contains a state machine
struct SuperState : public State
{
	// The state machine that is managed by the super state.
    StateMachine mInternalStateMachine;

    //!			Default Constructor
    SuperState(const std::string &name, Actor * actor);

	/*!			InternalEnter
     * \brief	Resets the internal state machine and calls the base InternalEnter.
     */
    void InternalEnter() override;

    /*!			InternalUpdate
	 * \brief	Updates the internal state machine first, then calls State::InternalUpdate()
	*/
	void InternalUpdate() override;

    /*!			InternalExit
     * \brief	Calls internal exit on the current state of the internal state machine. 
     */
    void InternalExit() override;

	// internal render
	void DebugRender(AEMtx33 * camMtx) override;

};

#endif