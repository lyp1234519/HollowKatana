#include "state_machine.h"

StateMachine::StateMachine() = default;

StateMachine::~StateMachine()
{
	for (auto& it : state_pool)
	{
		auto* ptr = it.second;
		if (ptr!=nullptr)
		{
			delete ptr;
		}
	}

	state_pool.clear();
}

void StateMachine::on_update(float delta)
{
	if (!current_state) return;

	if (need_init)
	{
		current_state->on_enter();
		need_init = false;
	}

	current_state->on_update(delta);

	transit();
}

StateNode* StateMachine::get_state(const std::string& id)
{
	return state_pool[id];
}

void StateMachine::set_entry(const std::string& id)
{
	current_state = state_pool[id];
	current_state_id = id;
}

void StateMachine::switch_to(const std::string& id)
{
	if (current_state) current_state->on_exit();
	current_state = state_pool[id];
	current_state_id = id;
	if (current_state) current_state->on_enter();
}

void StateMachine::register_state(const std::string& id, StateNode* state_node)
{
	state_pool[id] = state_node;
}

void StateMachine::add_edge
(const std::string& from_state,
	const std::string& to_state,
	const std::function<bool()>& condition)
{
	graph_nodes[from_state].edges.emplace_back(StateEdge(condition,to_state));
}

void StateMachine::transit()
{
	auto it = graph_nodes.find(current_state_id);
	if (it == graph_nodes.end())
		return;
	for (const auto& edge : it->second.edges)
	{
		if (edge.condition())
		{
			switch_to(edge.to_state);
			break;
		}
	}
}