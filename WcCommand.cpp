#include "WcCommand.h"
#include "Exception.h"

std::string WcCommand::processCommand(std::istream& in) const {
	std::string text = getText(in);
	return std::to_string(count(text));
}

int WcCommand::count(const std::string& text) const {
	if (m_pc.options[0] == "-w") {
		int counter = 0;
		size_t length = text.size();
		if (length == 0) {
			return 0;
		}
		size_t i = 0;
		while (i < length) {
			if (i > 0 && std::isspace(text[i]) && !(std::isspace(text[i - 1]))) {
				counter++;
			}
			i++;
		}
		if (!std::isspace(text[length - 1])) {
			counter++;
		}
		return counter;
	}
	else { // "mora" biti c, ne mora provera, ako ne padne u validate
		return (int)text.size();
	}
}

void WcCommand::validate() const {
	if (m_pc.options.empty()) {
		throw MissingOption("wc: opcija -w ili -c je obavezna");
	}
	if (m_pc.args.size() > 1) {
		throw WrongArgumentCount("wc: maksimalno 1 argument");
	}
	if (m_pc.options[0] != "-w" && m_pc.options[0] != "-c") {
		throw InvalidOption("wc: nepoznata opcija '" + m_pc.options[0] + "'");
	}
	if (m_pc.options.size() > 1) {   // SAMO JEDNA OPCIJA, OVO MOZDA I NE MORA
		throw InvalidOption("wc: samo jedna opcija je dozvoljana");
	}
}