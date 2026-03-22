#include "DateCommand.h"
#include "Exception.h"
#include <chrono>


std::string DateCommand::processCommand(std::istream& in) const {
	if (!m_pc.options.empty()) {
		throw InvalidOption("Ova komanda nema opcije");
	}
	using namespace std::chrono;
	auto now = system_clock::now();
	time_t t = system_clock::to_time_t(now);
	tm lt{};
	localtime_s(&lt, &t);
	std::string output;
	int day = lt.tm_mday;
	int month = lt.tm_mon + 1;
	int year = 1900 + lt.tm_year;
	std::string d = (day < 10 ? "0" : "") + std::to_string(day);
	std::string m = (month < 10 ? "0" : "") + std::to_string(month);
	output = d + "." + m + "." + std::to_string(year) + ".";
	//std::string output = std::to_string(lt.tm_mday) + "." + std::to_string(1 + lt.tm_mon) + "." + std::to_string(1900 + lt.tm_year);
	return output;
}