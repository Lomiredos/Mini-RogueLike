#include "Edible.h"
#include "GameManager.h"
#include "Player.h"

void SmallHealPotion::onUse() {
	GameManager::getInstance().getPlayer()->heal(2);
	std::cout << "heal de 2\n";
}

void BigHealPotion::onUse() {
	GameManager::getInstance().getPlayer()->heal(5);
	std::cout << "heal de 5\n";

}

void SmallManaPotion::onUse() {
	std::cout << "petit Mana\n";

	// TODO: mana pas encore implemente
}

void BigManaPotion::onUse() {
	// same
	std::cout << "grand Mana\n";

}
