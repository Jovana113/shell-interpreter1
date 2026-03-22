#include "EchoCommand.h"
#include "Exception.h"

std::string EchoCommand::processCommand(std::istream& in) const {
	std::string text = getText(in);
	return text;
}

void EchoCommand::validate() const {
	if (!m_pc.options.empty()) {
		throw InvalidOption("Ova komanda nema opcije");
	}
	if (m_pc.args.size() > 1) {
		throw WrongArgumentCount("echo: dozvoljen je tacno 1 argument");
	}
}
