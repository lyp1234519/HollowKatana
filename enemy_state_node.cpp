#include "enemy.h"
#include "character_manager.h"
#include "enemy_state_node.h"

EnemyAimState::EnemyAimState()
{
	timer.set_one_shot(true);
	timer.set_wait_time(0.5f);
	timer.set_on_timeout([&]()
		{
			Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
			enemy->set_gravity_enabled(true);
		});
}

void EnemyAimState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("aim");

	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	enemy->set_gravity_enabled(false);
	enemy->set_velocity({ 0, 0 });
	timer.restart();
}

void EnemyAimState::on_update(float delta)
{
	timer.on_update(delta);

	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	const Character* player = CharacterManager::instance()->get_player();

	enemy->set_facing_left(enemy->get_position().x > player->get_position().x);
}

void EnemyDashInAirState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("dash_in_air");

	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	const Character* player = CharacterManager::instance()->get_player();
	Vector2 pos_target = { player->get_position().x, player->get_floor_y() };
	enemy->set_velocity((pos_target - enemy->get_position()).normalize() * SPEED_DASH);
	enemy->set_dashing_in_air(true);
	enemy->set_gravity_enabled(false);
	enemy->on_dash();

	play_audio(_T("enemy_dash"), false);
}

void EnemyDashInAirState::on_update(float delta)
{
	/*Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();

	const Character* player = CharacterManager::instance()->get_player();

	enemy->set_facing_left(enemy->get_position().x > player->get_position().x);*/
}

void EnemyDashInAirState::on_exit()
{
	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();

	enemy->set_gravity_enabled(true);
	enemy->set_dashing_in_air(false);
}

EnemyDashOnFloorState::EnemyDashOnFloorState()
{
	timer.set_one_shot(true);
	timer.set_wait_time(0.5f);
	timer.set_on_timeout([&]()
		{
			Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
			enemy->set_dashing_on_floor(false);
		});
}

void EnemyDashOnFloorState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("dash_on_floor");

	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	enemy->set_velocity({ enemy->get_facing_left() ? -SPEED_DASH : SPEED_DASH, 0 });
	enemy->set_dashing_on_floor(true);
	enemy->on_dash();
	timer.restart();

	play_audio(_T("enemy_dash"), false);
}

void EnemyDashOnFloorState::on_update(float delta)
{
	timer.on_update(delta);
}

void EnemyDeadState::on_enter()
{
	MessageBox(GetHWnd(), _T("很好，这样能行。"), _T("挑战成功！"), MB_OK);
	exit(0);
}

void EnemyFallState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("fall");
}

void EnemyFallState::on_update(float delta){ }

EnemyIdleState::EnemyIdleState()
{
	timer.set_one_shot(true);
}

void EnemyIdleState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("idle");

	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	enemy->set_velocity({ 0, 0 });

	float wait_time = 0;
	if (enemy->get_hp() > 5)
		wait_time = range_random(0, 2) * 0.25f;	// 0.0s ~ 0.5s
	else
		wait_time = range_random(0, 1) * 0.25f;	// 0.0s ~ 0.25s

	timer.set_wait_time(wait_time);
	timer.restart();
}

void EnemyIdleState::on_update(float delta)
{
	timer.on_update(delta);
}

void EnemyIdleState::on_exit()
{
	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	enemy->set_facing_left(enemy->get_position().x > CharacterManager::instance()->get_player()->get_position().x);
}

void EnemyJumpState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("jump");

	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	enemy->set_velocity({ 0, -SPEED_JUMP });
}

void EnemyJumpState::on_update(float delta){ }

void EnemyRunState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("run");

	play_audio(_T("enemy_run"), true);
}

void EnemyRunState::on_update(float delta)
{
	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();

	const Vector2& pos_enemy = enemy->get_position();
	const Vector2& pos_player = CharacterManager::instance()->get_player()->get_position();
	enemy->set_velocity({ pos_enemy.x < pos_player.x ? SPEED_RUN : -SPEED_RUN, 0 });
}

void EnemyRunState::on_exit()
{
	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	enemy->set_velocity({ 0, 0 });
	stop_audio(_T("enemy_run"));
}

EnemySquatState::EnemySquatState()
{
	timer.set_one_shot(true);
	timer.set_wait_time(0.5f);
}

void EnemySquatState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("squat");

	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	enemy->set_facing_left(enemy->get_position().x > CharacterManager::instance()->get_player()->get_position().x);
	timer.restart();
}

void EnemySquatState::on_update(float delta)
{
	timer.on_update(delta);
}

EnemyThrowBarbState::EnemyThrowBarbState()
{
	timer.set_one_shot(true);
	timer.set_wait_time(0.8f);
	timer.set_on_timeout([&]()
		{
			Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
			enemy->throw_barbs();
		});
}

void EnemyThrowBarbState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("throw_barb");

	timer.restart();

	play_audio(_T("enemy_throw_barbs"), false);
}

void EnemyThrowBarbState::on_update(float delta)
{
	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();

	timer.on_update(delta);
}

EnemyThrowSilkState::EnemyThrowSilkState()
{
	timer.set_one_shot(true);
	timer.set_wait_time(0.9f);
	timer.set_on_timeout([&]()
		{
			Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
			enemy->set_gravity_enabled(true);
			enemy->set_throwing_silk(false);
		});
}

void EnemyThrowSilkState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("throw_silk");

	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
	enemy->set_gravity_enabled(false);
	enemy->set_throwing_silk(true);
	enemy->set_velocity({ 0, 0 });
	enemy->on_throw_silk();
	timer.restart();

	play_audio(_T("enemy_throw_silk"), false);
}

void EnemyThrowSilkState::on_update(float delta)
{
	timer.on_update(delta);
}

EnemyThrowSwordState::EnemyThrowSwordState()
{
	timer_throw.set_wait_time(0.65f);
	timer_throw.set_one_shot(true);
	timer_throw.set_on_timeout([&]()
		{
			Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();
			enemy->throw_sword();

			play_audio(_T("enemy_throw_sword"), false);
		});

	timer_switch.set_wait_time(1.0f);
	timer_switch.set_one_shot(true);
}

void EnemyThrowSwordState::on_enter()
{
	CharacterManager::instance()->get_enemy()->set_animation("throw_sword");
	timer_throw.restart();
	timer_switch.restart();
}

void EnemyThrowSwordState::on_update(float delta)
{
	Enemy* enemy = (Enemy*)CharacterManager::instance()->get_enemy();

	timer_throw.on_update(delta);
	timer_switch.on_update(delta);
}
