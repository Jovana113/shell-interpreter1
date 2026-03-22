#include "TimeCommand.h"
#include "Exception.h"
#include <chrono>

std::string TimeCommand::processCommand(std::istream& in) const {
	if (!m_pc.options.empty()) {
		throw InvalidOption("Ova komanda nema opcije");
	}
	using namespace std::chrono;
	auto now = system_clock::now();
	time_t t = system_clock::to_time_t(now);
	tm lt{};
	localtime_s(&lt, &t);
	std::string output;
	int hour = lt.tm_hour;
	int min = lt.tm_min;
	int sec = lt.tm_sec;
	std::string h = (hour < 10 ? "0" : "") + std::to_string(hour);
	std::string m = (min < 10 ? "0" : "") + std::to_string(min);
	std::string s = (sec < 10 ? "0" : "") + std::to_string(sec);
	output = h + ":" + m + ":" + s;
	//std::string output = std::to_string(lt.tm_hour) + ":" + std::to_string(lt.tm_min) + ":" + std::to_string(lt.tm_sec);
	return output;
}