#include "TouchCommand.h"
#include "Exception.h"
#include <fstream>

std::string TouchCommand::processCommand(std::istream& in) const {
	std::string file = m_pc.args[0].value;
	std::ifstream test(file);
	if (test.is_open()) {
		throw FileExist();
	}
	std::ofstream out(file);
	if (!out) {
		throw FileCreateException();
	}
	return "";
}

void TouchCommand::validate() const {
	if (!m_pc.options.empty()) {
		throw InvalidOption("Ova komanda nema opcije");
	}
	if (m_pc.args.size() != 1) {
		throw WrongArgumentCount("touch: ocekuje se ime fajla");
	}
}