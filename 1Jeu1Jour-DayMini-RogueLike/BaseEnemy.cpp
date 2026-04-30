#include "BaseEnemy.h"
#include "StateMachine.h"
#include "EnemyAction.h"
#include "EnemyCondition.h"
#include "GameManager.h"
#include "Player.h"
#include <cmath>

BaseEnemy::BaseEnemy(SDL_FRect _rect, float _speed, int _hp, const char* _json)
	: AliveEntity(_rect, _speed, _hp)
{
	setTexture(AssetsManager::getInstance().getTexture("TileSet"));
	GetAnimator().loadFromJson(_json);
	GetAnimator().play("Idle");
	GetAnimator().ApplyScale({ 64, 64 });
	GetAnimator().update(0.f, m_texture->getTexture());



	auto* idle = m_stateMachine.CreateAction<IdleEnemyBaseAction>(0);
	idle->CreateTransition(2)->AddCondition<PlayerInRangeCondition>();
	idle->CreateTransition(1)->AddCondition<IdleTimerExpiredCondition>();


	auto* patrol = m_stateMachine.CreateAction<PatrolEnemyBaseAction>(1);
	patrol->CreateTransition(2)->AddCondition<PlayerInRangeCondition>();
	patrol->CreateTransition(0)->AddCondition<PatrolDoneCondition>();

	auto* rush = m_stateMachine.CreateAction<RushEnemyBaseAction>(2);
	rush->CreateTransition(0)->AddCondition<PlayerOutOfRangeCondition>();

	m_stateMachine.SetState(0);
}


void BaseEnemy::calculatePath(Vector2D goalWorld)
{
	const Grid* grid = GameManager::getInstance().getPathGrid();
	if (!grid) return;

	m_path.clear();
	m_pathIndex = 0;
	MapCell start = grid->WorldToCell(getPosition());
	MapCell goal = grid->WorldToCell(goalWorld);
	m_path = PathFinder::getInstance()->FindPath(*grid, start, goal);
}

bool BaseEnemy::followPath()
{
	const Grid* grid = GameManager::getInstance().getPathGrid();
	if (!grid || m_path.empty()) return true;

	Vector2D position = getPosition();
	Vector2D targetPos = grid->CellToWorld(m_path[m_pathIndex]);
	setVelocity((targetPos - position).Normalized());

	if (position.Distance(targetPos) < 2.0f)
	{
		m_pathIndex++;
		if (m_pathIndex >= (int)m_path.size())
		{
			m_path.clear();
			m_pathIndex = 0;
			return true;
		}
	}
	return false;
}

void BaseEnemy::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;

	SDL_RendererFlip flip = (getVelocityX() < 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
	m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, flip);

	if (m_whiteTimer > 0.f) {
		float intensity = sinf(3.14159f * (1.f - m_whiteTimer / m_whiteDuration));
		Uint8 col = (Uint8)(255 * intensity);
		SDL_SetTextureColorMod(m_texture->getTexture(), col, 0, 0);
		SDL_SetTextureBlendMode(m_texture->getTexture(), SDL_BLENDMODE_MUL);
		m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, flip);
		SDL_SetTextureBlendMode(m_texture->getTexture(), SDL_BLENDMODE_BLEND);
		SDL_SetTextureColorMod(m_texture->getTexture(), 255, 255, 255);
	}
}

void BaseEnemy::update(float _dt)
{
	if (m_whiteTimer > 0.f) m_whiteTimer -= _dt;
	if (m_stunTimer > 0.f) m_stunTimer -= _dt;

	m_stateMachine.Update(_dt);

	m_rect.x += m_velocity.x * _dt * m_speed;
	m_rect.y += m_velocity.y * _dt * m_speed;

	m_animator.update(_dt, m_texture->getTexture());


}

void BaseEnemy::die()
{


	int nb_piece = GameManager::getInstance().getRandomNumber(2, 6);


	for (int i = 0; i < nb_piece; i++) {
		Vector2D offSet = { GameManager::getInstance().getRandomNumber(-20.f, 20.f), GameManager::getInstance().getRandomNumber(-20.f, 20.f) };
		Coin* c = GameManager::getInstance().createEntity<Coin>();
		c->setPosition(getPosition() + offSet);
	}

	//##TODO :
	//pop piece: later
	//bruit de mort: SoundManager::getInstance().playSound("dead");
	//particule : créer une classe Particule
}
