#pragma once
#include <string>
#include <functional>
#include <vector>
#include "state_node.h"

struct StateEdge
{
	StateEdge(const std::function<bool()>& condition,const std::string& to_state)
	{
		this->condition = condition;
		this->to_state = to_state;
	}
	std::function<bool()> condition;
	std::string to_state;
};

struct StateGraphNode
{
	std::vector<StateEdge> edges;
};