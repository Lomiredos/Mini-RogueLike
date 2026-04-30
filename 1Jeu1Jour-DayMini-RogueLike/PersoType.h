#pragma once

enum class PersoType {
	BLONDE_GIRL,
	BLONDE_GUY,
	BLUE_LIZARD,
	GREEN_LIZARD,
	ORANGE_GUY,
	ORANGE_KNIGHT,
	PINK_KNIGHT,
	WIZARD_F,
	WIZARD_M,
	YELLOW_GUY
};

struct PersoStats {
	int   health;
	int   mana;
	float speed;
};


//##TODO setMoreScpecifique stats
inline PersoStats getPersoStats(PersoType type)
{
	switch (type) {
		case PersoType::BLONDE_GIRL:   return { 4,  8,  270.f };
		case PersoType::BLONDE_GUY:    return { 5,  6,  310.f };
		case PersoType::BLUE_LIZARD:   return { 6,  4,  340.f };
		case PersoType::GREEN_LIZARD:  return { 6,  4,  330.f };
		case PersoType::ORANGE_GUY:    return { 5,  5,  300.f };
		case PersoType::ORANGE_KNIGHT: return { 8,  3,  270.f };
		case PersoType::PINK_KNIGHT:   return { 7,  4,  280.f };
		case PersoType::WIZARD_F:      return { 3, 14,  260.f };
		case PersoType::WIZARD_M:      return { 3, 12,  270.f };
		case PersoType::YELLOW_GUY:    return { 5,  7,  300.f };
	}
	return { 5, 10, 300.f };
}

inline const char* getPersoName(PersoType type)
{
	switch (type) {
		case PersoType::BLONDE_GIRL:   return "Blonde Girl";
		case PersoType::BLONDE_GUY:    return "Blonde Guy";
		case PersoType::BLUE_LIZARD:   return "Blue Lizard";
		case PersoType::GREEN_LIZARD:  return "Green Lizard";
		case PersoType::ORANGE_GUY:    return "Orange Guy";
		case PersoType::ORANGE_KNIGHT: return "Orange Knight";
		case PersoType::PINK_KNIGHT:   return "Pink Knight";
		case PersoType::WIZARD_F:      return "Wizard F";
		case PersoType::WIZARD_M:      return "Wizard M";
		case PersoType::YELLOW_GUY:    return "Yellow Guy";
	}
	return "";
}

inline const char* getPersoJsonPath(PersoType type)
{
	switch (type) {
		case PersoType::BLONDE_GIRL:   return "assets/JsonAnimation/Perso/BlondeGirl.json";
		case PersoType::BLONDE_GUY:    return "assets/JsonAnimation/Perso/BlondeGuy.json";
		case PersoType::BLUE_LIZARD:   return "assets/JsonAnimation/Perso/BlueLizard.json";
		case PersoType::GREEN_LIZARD:  return "assets/JsonAnimation/Perso/GreenLizard.json";
		case PersoType::ORANGE_GUY:    return "assets/JsonAnimation/Perso/OrangeGuy.json";
		case PersoType::ORANGE_KNIGHT: return "assets/JsonAnimation/Perso/OrangeKnight.json";
		case PersoType::PINK_KNIGHT:   return "assets/JsonAnimation/Perso/PinkKnight.json";
		case PersoType::WIZARD_F:      return "assets/JsonAnimation/Perso/WizardF.json";
		case PersoType::WIZARD_M:      return "assets/JsonAnimation/Perso/WizardM.json";
		case PersoType::YELLOW_GUY:    return "assets/JsonAnimation/Perso/YellowGuy.json";
	}
	return "";
}
