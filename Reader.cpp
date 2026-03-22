#include "Reader.h"
#include "Exception.h"
#include <iostream>
#define MAX_LENGTH 512

bool Reader :: getLine(std::string& line) {
	line.clear();
	int cnt = 0;
	int c;
	while (true) {
		c = getChar();
		if (c == EOF) {
			return !line.empty();
		}
		if (c == '\n') {
			if (!line.empty() && line.back() == '\r') {
				line.pop_back();  // ? ukloni \r
			}
			return true;
		}
		if (cnt < MAX_LENGTH) {
			line += static_cast<char>(c);
			cnt++;
		}
	}
}

FileReader::FileReader(const std::string& path)
	: m_in(path, std::ios::in) {
	if (!m_in) {
		throw FileNotExist();
	}
}

int FileReader::getChar() {
	return m_in.get();
}

int ConsoleReader::getChar() {
	return std::cin.get();
}