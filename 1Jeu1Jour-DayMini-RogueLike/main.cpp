
#include "GameManager.h"
#include <iostream>

int main(int argc, char* argv[]) {



	GameManager& GM = GameManager::getInstance();
	
	
	if (GM.init("Mini-RogueLike", 880, 880, 0) != 0) {
		std::cout << "quelque chose n'a pas marché lors de l'initialisation\n";
		return 1;
	}
	
	GM.run();
	
	GM.clean();

	return 0;
}