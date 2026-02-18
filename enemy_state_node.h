#ifndef _ENEMY_STATE_NODE_H_
#define _ENEMY_STATE_NODE_H_

#include "timer.h"
#include "state_node.h"
#include "enemy.h"

class EnemyAimState : public StateNode
{
	friend class Enemy;

public:
	EnemyAimState();
	~EnemyAimState() = default;

	void on_enter() override;
	void on_update(float delta) override;

private:
	Timer timer;

};

class EnemyDashInAirState : public StateNode
{
	friend class Enemy;

public:
	EnemyDashInAirState() = default;
	~EnemyDashInAirState() = default;

	void on_enter() override;
	void on_update(float delta) override;
	void on_exit() override;

private:
	const float SPEED_DASH = 1500.0f;

};

class EnemyDashOnFloorState : public StateNode
{
	friend class Enemy;

public:
	EnemyDashOnFloorState();
	~EnemyDashOnFloorState() = default;

	void on_enter() override;
	void on_update(float delta) override;

private:
	const float SPEED_DASH = 1000.0f;

private:
	Timer timer;

};

class EnemyDeadState : public StateNode
{
	friend class Enemy;

public:
	EnemyDeadState() = default;
	~EnemyDeadState() = default;

	void on_enter() override;

};

class EnemyFallState : public StateNode
{
	friend class Enemy;

public:
	EnemyFallState() = default;
	~EnemyFallState() = default;

	void on_enter() override;
	void on_update(float delta) override;

};

class EnemyIdleState : public StateNode
{
	friend class Enemy;

public:
	EnemyIdleState();
	~EnemyIdleState() = default;

	void on_enter() override;
	void on_update(float delta) override;
	void on_exit() override;

private:
	Timer timer;

};

class EnemyJumpState : public StateNode
{
	friend class Enemy;

public:
	EnemyJumpState() = default;
	~EnemyJumpState() = default;

	void on_enter() override;
	void on_update(float delta) override;

private:
	const float SPEED_JUMP = 1000.0f;

};

class EnemyRunState : public StateNode
{
	friend class Enemy;

public:
	EnemyRunState() = default;
	~EnemyRunState() = default;

	void on_enter() override;
	void on_update(float delta) override;
	void on_exit() override;

private:
	const float MIN_DIS = 350.0f;
	const float SPEED_RUN = 500.0f;

};

class EnemySquatState : public StateNode
{
	friend class Enemy;

public:
	EnemySquatState();
	~EnemySquatState() = default;

	void on_enter() override;
	void on_update(float delta) override;

private:
	Timer timer;

};

class EnemyThrowBarbState : public StateNode
{
	friend class Enemy;

public:
	EnemyThrowBarbState();
	~EnemyThrowBarbState() = default;

	void on_enter() override;
	void on_update(float delta) override;

private:
	Timer timer;

};

class EnemyThrowSilkState : public StateNode
{
	friend class Enemy;

public:
	EnemyThrowSilkState();
	~EnemyThrowSilkState() = default;

	void on_enter() override;
	void on_update(float delta) override;

public:
	Timer timer;

};

class EnemyThrowSwordState : public StateNode
{
	friend class Enemy;

public:
	EnemyThrowSwordState();
	~EnemyThrowSwordState() = default;

	void on_enter() override;
	void on_update(float delta) override;

private:
	Timer timer_throw;
	Timer timer_switch;

};

#endif // !_ENEMY_STATE_NODE_H_
