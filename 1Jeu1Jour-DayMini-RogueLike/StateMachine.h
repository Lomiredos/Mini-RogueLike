#pragma once

#include "Action.h"

#include <vector>

template<typename T>
class StateMachine
{
	std::vector<Action<T>*> mActions;
	int mCurrentState;

	T* mOwner;

public:

	StateMachine(T* owner, int stateCount);
	~StateMachine();

	void Update(float deltaTime);
	void SetState(int state);

	int GetCurrentState() const { return mCurrentState; }

	template<typename U>
	U* CreateAction(int state);
};

#include "StateMachine.inl"

