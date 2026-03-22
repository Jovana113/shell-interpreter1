#include "TruncateCommand.h"
#include "Exception.h"
#include <fstream>

std::string TruncateCommand::processCommand(std::istream& in) const {
	const std::string& path = m_pc.args[0].value;

	std::ofstream f(path, std::ios::trunc);
	if (!f) {
		throw FileCreateException();
	}
	return "";
}

void TruncateCommand::validate() const {
	if (!m_pc.options.empty()) {
		throw InvalidOption("Ova komanda nema opcije");
	}
	if (m_pc.args.size() != 1) {
		throw WrongArgumentCount("Komanda ocekuje jedan argument");
	}
}