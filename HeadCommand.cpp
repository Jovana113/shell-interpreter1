#include "HeadCommand.h"
#include "Exception.h"

std::string HeadCommand::processCommand(std::istream& in) const {
	std::string option = m_pc.options[0];
	std::string numOfLines = option.substr(2);
	int lines = std::stoi(numOfLines);
	std::string text = getText(in);
	return getFirstLines(text, lines);

}

std::string HeadCommand::getFirstLines(const std::string& text, int lines) const {
	int i = 0;
	int length = (int)text.length();
	if (lines <= 0) return "";
	for (; i < length; i++) {
		if (text[i] == '\n') {
			lines--;
		}
		if (lines == 0) {
			i++;
			break;
		}
	}
	return text.substr(0, i);
}

void HeadCommand::validate() const {
	if (m_pc.options.empty()) {
		throw MissingOption("head: opcija -n je obavezna");
	}

	std::string option = m_pc.options[0];
	if (option.size() < 3 || option.size() > 7 || option[0] != '-' || option[1] != 'n') {
		throw InvalidOption("Nije odgovarajuci oblik opcije");
	}

	std::string numOfLines = option.substr(2);
	for (char c : numOfLines) {
		if (!std::isdigit(c)) {
			throw InvalidOption("Nije broj vec nesto drugo (slovo, znak...)");
		}
	}

	if (m_pc.args.size() > 1) {
		throw WrongArgumentCount("Head: dozvoljen je tacno 1 argument");
	}
}