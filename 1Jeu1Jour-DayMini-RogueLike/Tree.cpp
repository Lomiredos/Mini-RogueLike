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
	
	{7,  "Heal", 10,  {100, -200} , {0} , [] {GameManager::getInstance().GotSucces(7);  GameManager::getInstance().upgradeHeal(); }},
	{8,  "Heal", 50,  {100, -400} , {7} , [] {GameManager::getInstance().GotSucces(8);  GameManager::getInstance().upgradeHeal(); }},
	{9,  "Heal", 100, {100, -600} , {8} , [] {GameManager::getInstance().GotSucces(9);  GameManager::getInstance().upgradeHeal(); }},
	{10, "Heal", 150, {100, -800} , {9} , [] {GameManager::getInstance().GotSucces(10); GameManager::getInstance().upgradeHeal(); }},
	{11, "Heal", 200, {100, -1000}, {10}, [] {GameManager::getInstance().GotSucces(11); GameManager::getInstance().upgradeHeal(); }},
	{12, "Heal", 250, {100, -1200}, {11}, [] {GameManager::getInstance().GotSucces(12); GameManager::getInstance().upgradeHeal(); }},
	{13, "Heal", 300, {100, -1400}, {12}, [] {GameManager::getInstance().GotSucces(13); GameManager::getInstance().upgradeHeal(); }},
	{14, "Heal", 350, {100, -1600}, {13}, [] {GameManager::getInstance().GotSucces(14); GameManager::getInstance().upgradeHeal(); }},
	{15, "Heal", 400, {100, -1800}, {14}, [] {GameManager::getInstance().GotSucces(15); GameManager::getInstance().upgradeHeal(); }},
	{16, "Heal", 450, {100, -2000}, {15}, [] {GameManager::getInstance().GotSucces(16); GameManager::getInstance().upgradeHeal(); }},

	{17, "Mana", 10,  {-100, -200} , {0} , [] {GameManager::getInstance().GotSucces(17);  GameManager::getInstance().upgradeMana(); }},
	{18, "Mana", 50,  {-100, -400} , {17} , []{GameManager::getInstance().GotSucces(18);  GameManager::getInstance().upgradeMana(); }},
	{19, "Mana", 100, {-100, -600} , {18} , []{GameManager::getInstance().GotSucces(19);  GameManager::getInstance().upgradeMana(); }},
	{20, "Mana", 150, {-100, -800} , {19} , []{GameManager::getInstance().GotSucces(20); GameManager::getInstance().upgradeMana(); }},
	{21, "Mana", 200, {-100, -1000}, {20}, [] {GameManager::getInstance().GotSucces(21); GameManager::getInstance().upgradeMana(); }},
	{22, "Mana", 250, {-100, -1200}, {21}, [] {GameManager::getInstance().GotSucces(22); GameManager::getInstance().upgradeMana(); }},
	{23, "Mana", 300, {-100, -1400}, {22}, [] {GameManager::getInstance().GotSucces(23); GameManager::getInstance().upgradeMana(); }},
	{24, "Mana", 350, {-100, -1600}, {23}, [] {GameManager::getInstance().GotSucces(24); GameManager::getInstance().upgradeMana(); }},
	{25, "Mana", 400, {-100, -1800}, {24}, [] {GameManager::getInstance().GotSucces(25); GameManager::getInstance().upgradeMana(); }},
	{26, "Mana", 450, {-100, -2000}, {25}, [] {GameManager::getInstance().GotSucces(26); GameManager::getInstance().upgradeMana(); }},

	{27, "Speed", 10,  {400, -200} , {0} , [] {GameManager::getInstance().GotSucces(27); GameManager::getInstance().upgradeSpeed(); }},
	{28, "Speed", 50,  {400, -400} , {27}, [] {GameManager::getInstance().GotSucces(28);GameManager::getInstance().upgradeSpeed(); }},
	{29, "Speed", 100, {400, -600} , {28}, [] {GameManager::getInstance().GotSucces(29);GameManager::getInstance().upgradeSpeed(); }},
	{30, "Speed", 150, {400, -600} , {29}, [] {GameManager::getInstance().GotSucces(30);GameManager::getInstance().upgradeSpeed(); }},
	{31, "Speed", 200, {400, -800} , {30}, [] {GameManager::getInstance().GotSucces(31);GameManager::getInstance().upgradeSpeed(); }},
	{32, "Speed", 250, {400, -1000}, {31}, [] {GameManager::getInstance().GotSucces(32); GameManager::getInstance().upgradeSpeed(); }},
	{33, "Speed", 300, {400, -1200}, {32}, [] {GameManager::getInstance().GotSucces(33); GameManager::getInstance().upgradeSpeed(); }},
	{34, "Speed", 350, {400, -1400}, {33}, [] {GameManager::getInstance().GotSucces(34); GameManager::getInstance().upgradeSpeed(); }},
	{35, "Speed", 400, {400, -1600}, {34}, [] {GameManager::getInstance().GotSucces(35); GameManager::getInstance().upgradeSpeed(); }},
	{36, "Speed", 450, {400, -1800}, {35}, [] {GameManager::getInstance().GotSucces(36); GameManager::getInstance().upgradeSpeed(); }},

	{37, "Money", 10,  {-400, -200} , {0} , [] {GameManager::getInstance().GotSucces(37); GameManager::getInstance().upgradeMoneyMult(); }},
	{38, "Money", 50,  {-400, -400} , {37}, [] {GameManager::getInstance().GotSucces(38); GameManager::getInstance().upgradeMoneyMult(); }},
	{39, "Money", 100, {-400, -600} , {38}, [] {GameManager::getInstance().GotSucces(39); GameManager::getInstance().upgradeMoneyMult(); }},
	{40, "Money", 150, {-400, -600} , {39}, [] {GameManager::getInstance().GotSucces(40); GameManager::getInstance().upgradeMoneyMult(); }},
	{41, "Money", 200, {-400, -800} , {40}, [] {GameManager::getInstance().GotSucces(41); GameManager::getInstance().upgradeMoneyMult(); }},
	{42, "Money", 250, {-400, -1000}, {41}, [] {GameManager::getInstance().GotSucces(42); GameManager::getInstance().upgradeMoneyMult(); }},
	{43, "Money", 300, {-400, -1200}, {42}, [] {GameManager::getInstance().GotSucces(43); GameManager::getInstance().upgradeMoneyMult(); }},
	{44, "Money", 350, {-400, -1400}, {43}, [] {GameManager::getInstance().GotSucces(44); GameManager::getInstance().upgradeMoneyMult(); }},
	{45, "Money", 400, {-400, -1600}, {44}, [] {GameManager::getInstance().GotSucces(45); GameManager::getInstance().upgradeMoneyMult(); }},
	{46, "Money", 450, {-400, -1800}, {45}, [] {GameManager::getInstance().GotSucces(46); GameManager::getInstance().upgradeMoneyMult(); }},
};