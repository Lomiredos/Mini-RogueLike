#include "EnemyCondition.h"
#include "GameManager.h"
#include "Player.h"

bool PlayerInRangeCondition::OnTest(BaseEnemy* owner)
{
	Player* player = GameManager::getInstance().getPlayer();
	if (!player) return false;
	return owner->getPosition().Distance(player->getPosition()) <= owner->getDetectionRange();
}

bool PlayerOutOfRangeCondition::OnTest(BaseEnemy* owner)
{
	Player* player = GameManager::getInstance().getPlayer();
	if (!player) return true;
	return owner->getPosition().Distance(player->getPosition()) > owner->getDetectionRange();
}

bool IdleTimerExpiredCondition::OnTest(BaseEnemy* owner)
{
	return owner->m_idleTimer >= owner->m_idleDuration;
}

bool PatrolDoneCondition::OnTest(BaseEnemy* owner)
{
	return owner->m_patrolDone;
}
