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
	const Grid* grid = GameManager::getInstance().getPathGrid();
	if (!grid) return;

	Vector2D position  = getPosition();
	Vector2D playerPos = GameManager::getInstance().getPlayer()->getPosition();

	path.clear();
	pathIndex = 0;
	MapCell start = grid->WorldToCell(position);
	MapCell goal  = grid->WorldToCell(playerPos);

	path = PathFinder::getInstance()->FindPath(*grid, start, goal);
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
	Entity::update(_dt);

	const Grid* grid = GameManager::getInstance().getPathGrid();
	if (!grid) return;

	Vector2D position  = getPosition();
	Vector2D playerPos = GameManager::getInstance().getPlayer()->getPosition();

	// Recalcul du chemin toutes les 500ms ou si le chemin est vide
	m_pathTimer -= _dt;
	if (path.empty() || m_pathTimer <= 0.f)
	{
		calculatePath();
		m_pathTimer = 500.f;
	}

	if (!path.empty())
	{
		Vector2D targetPos = grid->CellToWorld(path[pathIndex]);
		setVelocity((targetPos - position).Normalized());

		if (position.Distance(targetPos) < 2.0f)
		{
			pathIndex++;
			if (pathIndex >= (int)path.size())
			{
				path.clear();
				pathIndex = 0;
			}
		}
	}

	m_Animation->Update(_dt);
}

void Enemy::die()
{
	m_isDead = true;
	m_velocity = { 0, 0 };
	SoundManager::getInstance().playSound("dead");
}


