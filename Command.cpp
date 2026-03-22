//#define _CRT_SECURE_NO_WARNINGS
#include "Command.h"
#include <fstream>
#include <iostream>
#include "Exception.h"

std::ostream* Command::s_currentOut = &std::cout;


void Command::execute (std::istream& in, std::ostream& out) const {
	validate();

	std::ostream* old = s_currentOut;
	s_currentOut = &out;

	std::string result = processCommand(in);

	if (!result.empty()) {
		out << result;
		if (&out == &std::cout) {
			bool eofFromConsole = (&in == &std::cin) && in.eof();
			if (result.back() != '\n' && !eofFromConsole) {
				out << '\n';
			}
		}
	}
	s_currentOut = old;
}

std::string Command::getText(std::istream& in) const {
	if (!m_pc.args.empty()) {
		if (m_pc.args[0].quoted) return m_pc.args[0].value;
		else return getFileText(m_pc.args[0].value);
	}
	return getInputText(in);
}

std::string Command::getFileText(const std::string& path) const {
	std::ifstream file(path);
	if (!file) {
		throw FileNotExist();
	}
	std::string result;
	int ch;
	while ((ch = file.get()) != EOF) {
		result += (char)ch;
	}
	return result;
}

std::string Command::getInputText(std::istream& in) const {
	std::string result, line;
	bool first = true;
	while (std::getline(in, line)) {
		if (!first) {
			result += "\n";
		}
		result += line;
		first = false;
	};

	if (&in == &std::cin) {
		if (!result.empty()) {
			result += "\n";
		}
		else {
			result = "\n";
		}
		std::cin.clear();
	}

	return result;
}

void Command::writeToFile(const std::string& path, const std::string& text, bool append) const {
	std::ios::openmode mode = std::ios::out;
	if (append) mode |= std::ios::app;
	std::ofstream file(path, mode);
	if (!file) throw FileCreateException();
	file << text;
}
