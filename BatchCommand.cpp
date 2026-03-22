#include "BatchCommand.h"
#include "Exception.h"
#include "Interpreter.h"
#include "Reader.h"
#include <iostream>
#include <fstream>

std::string BatchCommand::processCommand(std::istream& in) const {
	const std::string& path = m_pc.args[0].value;
	std::ostream& out = currentOut();
	try {
		FileReader reader(path);
		std::string line;
		bool firstLine = true;
		int lineNumber = 0;
		while (reader.getLine(line)) {
			lineNumber++;
			if (!line.empty() && line.back() == '\r') {
				line.pop_back();
			}
			if (line.empty()) continue;
			try {
				Interpreter::Instance()->interpreterLine(line, out);
			}
			catch (const std::exception& e) {
				out << e.what() << "\n";
			}
		}
	}
	catch (const FileNotExist& e) {
		out << "Batch: fajl ne postoji!\n";
	}
	catch (const std::exception& e) {
		out<< e.what() << "\n";
	}
	return "";

}

void BatchCommand::validate() const {
	if (!m_pc.options.empty()) {
		throw InvalidOption("Ova komanda nema opcije");
	}
	if (m_pc.args.size() != 1) {
		throw WrongArgumentCount("Komanda batch ocekuje jedan argument");
	}

}