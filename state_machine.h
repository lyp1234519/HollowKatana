#ifndef _STATE_MACHINE_H_
#define _STATE_MACHINE_H_

#include "state_node.h"

#include <string>
#include <graphics.h>
#include <unordered_map>
#include "state_edge.h"

class StateMachine
{
public:
	StateMachine();
	~StateMachine();

	void on_update(float delta);

	StateNode* get_state(const std::string& id);
	void set_entry(const std::string& id);
	void register_state(const std::string& id, StateNode* state_node);
	void add_edge(const std::string& from_state,
		const std::string& to_state,
		const std::function<bool()>& condition);

private:
	void transit();

	void switch_to(const std::string& id);

private:
	bool need_init = true;
	StateNode* current_state = nullptr;
	std::string current_state_id;
	std::unordered_map<std::string, StateNode*> state_pool;
	std::unordered_map<std::string, StateGraphNode> graph_nodes;
};

#endif // !_STATE_MACHINE_H_
