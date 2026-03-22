#include "PromptCommand.h"
#include "Interpreter.h"
#include "Exception.h"

std::string PromptCommand::processCommand(std::istream& in) const {
	if (!m_pc.options.empty() && m_pc.options[0] == "-t") {
		Interpreter::Instance()->setTempPrompt(m_pc.args[0].value);
	}
	else {
		Interpreter::Instance()->setPrompt(m_pc.args[0].value);
	}
	return "";
}

void PromptCommand::validate() const {
	//if (!m_pc.options.empty()) {
	//	throw InvalidOption("Ova komanda nema opcije");
	//}
	if (m_pc.args.size() != 1) {
		throw WrongArgumentCount("Komanda prompt ocekuje tacno 1 argument");
	}
	if (!m_pc.args[0].quoted) {
		throw InvalidArgument("Argument mora biti pod navodnicima u komandi prompt");
	}
}