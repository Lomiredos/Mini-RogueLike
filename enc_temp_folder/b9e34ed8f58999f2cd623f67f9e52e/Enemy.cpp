#include "Enemy.h"
#include "EnemyAction.h"
#include "EnemyCondition.h"
#include "EnemyTransition.h"
#include "GameManager.h"
#include "Player.h"

Enemy::Enemy(SDL_FRect _rect, float _speed) : Entity(_rect, _speed)
{
	m_Animation = new StateMachine<Enemy>(this, 3);

	IdleEnemyAction* idle = m_Animation->CreateAction<IdleEnemyAction>(1);
	auto EnemyGoIdle = idle->CreateTransition(1);
	EnemyGoIdle->AddCondition<EnemieStopMovingCondition>(1);

	MoveEnemyAction* walk = m_Animation->CreateAction<MoveEnemyAction>(2);
	auto EnemyGoRun = walk->CreateTransition(1);
	EnemyGoRun->AddCondition<EnemieMovingCondition>(1);
	
	spawnPos = getPosition();

	mapGrid = new Grid(110*32,110*32);

	m_Animation->SetState(1);

	m_texture = IMG_LoadTexture(GameManager::getInstance().getRenderer(), "assets/TileSet.png");

	if (m_texture == NULL) _ASSERT(false);
}

Enemy::~Enemy()
{
	delete m_Animation;
	if (m_texture) SDL_DestroyTexture(m_texture);
}

void Enemy::calculatePath()
{
	Vector2D position = getPosition();
	Vector2D playerPos = GameManager::getInstance().getPlayer()->getPosition();

	std::cout << playerPos.x << "  " << playerPos.y << std::endl;

	path.clear();
	MapCell start = mapGrid->WorldToCell(position);
	MapCell goal = mapGrid->WorldToCell(playerPos);

	path = PathFinder::getInstance()->FindPath(*mapGrid, start, goal);
}

void Enemy::reset(SDL_FRect _rect)
{
	m_rect = _rect;
	m_velocity = { 0, 0 };
	m_isDead = false;
}

void Enemy::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;

	SDL_RenderCopyF(_renderer, m_texture, &textureRect, &screenRect);
}

void Enemy::update(float _dt)
{
	Vector2D translation = m_velocity;

	m_rect.x += translation.x * _dt * m_speed;
	m_rect.y += translation.y * _dt * m_speed;

	Vector2D position = getPosition();
	Vector2D playerPos = GameManager::getInstance().getPlayer()->getPosition();
	
	if (position.Distance(playerPos) <=150.f)
	{
		if (path.empty())
			calculatePath();

		Vector2D targetPos;

		if (!path.empty())
		{
			MapCell target = path[pathIndex];
			targetPos = mapGrid->CellToWorld(target);
			targetPos.x = targetPos.x + 16; targetPos.y = targetPos.y + 16;
			
			setVelocity((targetPos - position).Normalized());
		}

		if ((position.Distance(targetPos)) < 2.0f)
		{
			pathIndex++;
			if (pathIndex >= path.size())
			{
				path.clear(); pathIndex = 0;
			}
		}

		m_Animation->Update(_dt);
	}
}

void Enemy::die()
{
	m_isDead = true;
	m_velocity = { 0, 0 };
	SoundManager::getInstance().playSound("dead");
}


