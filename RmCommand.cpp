#include "RmCommand.h"
#include "Exception.h"

std::string RmCommand::processCommand(std::istream& in) const {
	const std::string& path = m_pc.args[0].value;
	if (std::remove(path.c_str()) != 0) {
		throw FileNotExist();
	}
	return "";
}

void RmCommand::validate() const {
	if (!m_pc.options.empty()) {
		throw InvalidOption("Ova komanda nema opcije");
	}
	if (m_pc.args.size() != 1) {
		throw WrongArgumentCount("Komanda ocekuje jedan argument");
	}
}