#include "Tree.h"
#include "GameManager.h"

SkillNode SKILLS[] = {
	
	{0, "The Beggining", 0, {0, 0}, {}, [] {GameManager::getInstance().GotSucces(0);}},
	
	{1, "Inventory", 10,    {0, 200}, {0}, [] {GameManager::getInstance().GotSucces(1);  GameManager::getInstance().upgradeInventory(); }},
	{2, "Inventory", 100,   {0, 400}, {1}, [] {GameManager::getInstance().GotSucces(2);  GameManager::getInstance().upgradeInventory(); }},
	{3, "Inventory", 500,   {0, 400}, {2}, [] {GameManager::getInstance().GotSucces(3);  GameManager::getInstance().upgradeInventory(); }},
	{4, "Inventory", 1000,  {0, 600}, {3}, [] {GameManager::getInstance().GotSucces(4);  GameManager::getInstance().upgradeInventory(); }},
	{5, "Inventory", 5000,  {0, 800}, {4}, [] {GameManager::getInstance().GotSucces(5);  GameManager::getInstance().upgradeInventory(); }},
	{6, "Inventory", 10000, {0, 1000},{5}, [] {GameManager::getInstance().GotSucces(6);  GameManager::getInstance().upgradeInventory(); }},
	
	{7,  "Heal", 10,  {100, -200} , {0} , [] {GameManager::getInstance().GotSucces(7);  GameManager::getInstance().upgradeHeal(5); }},
	{8,  "Heal", 50,  {100, -400} , {7} , [] {GameManager::getInstance().GotSucces(8);  GameManager::getInstance().upgradeHeal(6); }},
	{9,  "Heal", 100, {100, -600} , {8} , [] {GameManager::getInstance().GotSucces(9);  GameManager::getInstance().upgradeHeal(7); }},
	{10, "Heal", 150, {100, -800} , {9} , [] {GameManager::getInstance().GotSucces(10); GameManager::getInstance().upgradeHeal(8); }},
	{11, "Heal", 200, {100, -1000}, {10}, [] {GameManager::getInstance().GotSucces(11); GameManager::getInstance().upgradeHeal(9); }},
	{12, "Heal", 250, {100, -1200}, {11}, [] {GameManager::getInstance().GotSucces(12); GameManager::getInstance().upgradeHeal(10); }},
	{13, "Heal", 300, {100, -1400}, {12}, [] {GameManager::getInstance().GotSucces(13); GameManager::getInstance().upgradeHeal(11); }},
	{14, "Heal", 350, {100, -1600}, {13}, [] {GameManager::getInstance().GotSucces(14); GameManager::getInstance().upgradeHeal(12); }},
	{15, "Heal", 400, {100, -1800}, {14}, [] {GameManager::getInstance().GotSucces(15); GameManager::getInstance().upgradeHeal(13); }},
	{16, "Heal", 450, {100, -2000}, {15}, [] {GameManager::getInstance().GotSucces(16); GameManager::getInstance().upgradeHeal(14); }},

	{17, "Mana", 10,  {-100, -200} , {0} , [] {GameManager::getInstance().GotSucces(17);  GameManager::getInstance().upgradeMana(); }},
	{18, "Mana", 50,  {-100, -400} , {17} , [] {GameManager::getInstance().GotSucces(18);  GameManager::getInstance().upgradeMana(); }},
	{19, "Mana", 100, {-100, -600} , {18} , [] {GameManager::getInstance().GotSucces(19);  GameManager::getInstance().upgradeMana(); }},
	{20, "Mana", 150, {-100, -800} , {19} , [] {GameManager::getInstance().GotSucces(20); GameManager::getInstance().upgradeMana(); }},
	{21, "Mana", 200, {-100, -1000}, {20}, [] {GameManager::getInstance().GotSucces(21); GameManager::getInstance().upgradeMana(); }},
	{22, "Mana", 250, {-100, -1200}, {21}, [] {GameManager::getInstance().GotSucces(22); GameManager::getInstance().upgradeMana(); }},
	{23, "Mana", 300, {-100, -1400}, {22}, [] {GameManager::getInstance().GotSucces(23); GameManager::getInstance().upgradeMana(); }},
	{24, "Mana", 350, {-100, -1600}, {23}, [] {GameManager::getInstance().GotSucces(24); GameManager::getInstance().upgradeMana(); }},
	{25, "Mana", 400, {-100, -1800}, {24}, [] {GameManager::getInstance().GotSucces(25); GameManager::getInstance().upgradeMana(); }},
	{26, "Mana", 450, {-100, -2000}, {25}, [] {GameManager::getInstance().GotSucces(26); GameManager::getInstance().upgradeMana(); }},


};