#include "Edible.h"
#include "GameManager.h"
#include "Player.h"

void SmallHealPotion::onUse() {
	GameManager::getInstance().getPlayer()->heal(2);
}

void BigHealPotion::onUse() {
	GameManager::getInstance().getPlayer()->heal(5);

}

void SmallManaPotion::onUse() {
	GameManager::getInstance().getPlayer()->addMana(10);
}

void BigManaPotion::onUse() {
	GameManager::getInstance().getPlayer()->addMana(20);


}
