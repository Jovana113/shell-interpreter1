#include "TrCommand.h"
#include "Exception.h"
#include <iostream>



std::string TrCommand::processCommand(std::istream& in) const {
	std::string text = getTextInput(in);
	int whatIndex = -1;
	std::string what;
	for (int i = 0; i < m_pc.args.size(); i++) {
		if (m_pc.args[i].value.size() > 0 && m_pc.args[i].value[0] == '-') {
			what = m_pc.args[i].value.substr(1);
			whatIndex = i;
			break;
		}
	}
	std::string with = getWithValue();
	std::string result = replaceText(text, what, with);
	return result;

}


std::string TrCommand::getTextInput(std::istream& in) const {
	if (m_pc.args.size() == 1) {
		return getInputText(in);
	}
	else if (m_pc.args.size() == 2) {
		if (m_pc.args[0].value.size() > 0 && m_pc.args[0].value[0] == '-') {
			return getInputText(in);
		}

		if (m_pc.args[0].quoted) {
			return m_pc.args[0].value;  
		}
		return getFileText(m_pc.args[0].value);  
	}
	else if (m_pc.args.size() == 3) {
		if (m_pc.args[0].quoted) {
			return m_pc.args[0].value;
		}
		return getFileText(m_pc.args[0].value);
	}
	return "";
}

std::string TrCommand::getWithValue() const {
	std::string with = "";
	if (m_pc.args.size() == 1) {
		return with;
	}
	if (m_pc.args.size() == 2) {
		if (m_pc.args[0].value[0] == '-') {
			with = m_pc.args[1].value;  
			return with;
		}
		return "";
	}
	if(m_pc.args.size() == 3) {
		with = m_pc.args[2].value;
		return with;
	}
	return "";
}

std::string TrCommand::replaceText(std::string& text, std::string& what, std::string& with) const {
	std::string out;
	out.reserve(text.size());

	size_t pos = 0;
	while (true) {
		size_t p = text.find(what, pos);
		if (p == std::string::npos) {
			out.append(text, pos, std::string::npos);
			break;
		}
		out.append(text, pos, p - pos);
		out += with;
		pos = p + what.size();
	}

	return out;

}

void TrCommand::validate() const {
	if (m_pc.args.empty()) {
		throw MissingOption("tr ocekuje -what");
	}
	int whatIndex = -1;
	for (int i = 0; i < m_pc.args.size(); i++) {
		if (m_pc.args[i].value.size() > 0 && m_pc.args[i].value[0] == '-') {
			whatIndex = i;
			break;
		}
	}
	if (whatIndex == -1) {
		throw MissingOption("tr: -what je obavezan");
	}
	const std::string opt = m_pc.args[whatIndex].value;
	if (opt.size() < 2 || opt[0] != '-') {
		throw InvalidOption("tr: oblik opcije mora biti -what");
	}
	const std::string what = opt.substr(1);
	if (what.empty()) {
		throw InvalidOption("tr: what ne sme biti prazan");
	}
	if (m_pc.args.size() > 3) {
		throw WrongArgumentCount("tr ima maksimalno 2 argumenta");
	}
}