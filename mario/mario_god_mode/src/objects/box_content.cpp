#include "box_content.hpp"

#include <algorithm>
#include <array>
#include <random>

#include "coord.hpp"
#include "god_mode_power_up.hpp"
#include "ui_factory.hpp"
#include "water_walking_power_up.hpp"

using reo::BoxContent;
using reo::GodModeBoxContent;
using reo::MoneyBoxContent;
using reo::RandomBoxContent;
using reo::WaterWalkingBoxContent;

void MoneyBoxContent::spawn(
	reo::UIFactory& factory,
	const reo::Coord& position
) const noexcept {
	factory.create_money(position, 3, 2);
}

GodModeBoxContent::GodModeBoxContent(const int duration_ms) noexcept
	: duration_ms_(duration_ms) {}

void GodModeBoxContent::spawn(
	reo::UIFactory& factory,
	const reo::Coord& position
) const noexcept {
	factory.create_god_mode_power_up(position, 3, 2, duration_ms_);
}

WaterWalkingBoxContent::WaterWalkingBoxContent(const int duration_ms) noexcept
	: duration_ms_(duration_ms) {}

void WaterWalkingBoxContent::spawn(
	reo::UIFactory& factory,
	const reo::Coord& position
) const noexcept {
	factory.create_water_walking_power_up(position, 3, 2, duration_ms_);
}

void RandomBoxContent::spawn(
	reo::UIFactory& factory,
	const reo::Coord& position
) const noexcept {
	static std::mt19937 generator{std::random_device{}()};
	std::uniform_int_distribution<int> distribution(0, 99);

	MoneyBoxContent money;
	GodModeBoxContent god_mode{reo::GodModePowerUp::DEFAULT_DURATION_MS};
	WaterWalkingBoxContent water_walking{
		reo::WaterWalkingPowerUp::DEFAULT_DURATION_MS
	};

	// Таблица хранит указатели на базовый тип. Выбор выполняется случайно,
	// а создание конкретного бонуса — виртуальным вызовом spawn().
	std::array<const BoxContent*, 100> contents{};
	std::fill_n(contents.begin(), 65, &money);
	std::fill_n(contents.begin() + 65, 18, &god_mode);
	std::fill(contents.begin() + 83, contents.end(), &water_walking);

	contents[distribution(generator)]->spawn(factory, position);
}
