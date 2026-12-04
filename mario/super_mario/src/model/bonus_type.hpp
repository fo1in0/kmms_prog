#pragma once

namespace biv {
	// Что лежит в ящике / что может выпасть из ящика.
	enum class BonusType {
		MONEY,          // обычные деньги
		IMMORTALITY,    // звезда: бессмертие на 15 секунд
		IMMORTALITY_LEVEL, // звезда: бессмертие до конца уровня
		WATER_WALKING,  // хождение по воде
		RANDOM          // деньги или (иногда) один из бонусов выше
	};
}
