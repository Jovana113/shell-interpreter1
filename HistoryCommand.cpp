#include "HistoryCommand.h"
#include "Exception.h"
#include "Interpreter.h"

std::string HistoryCommand::processCommand(std::istream& in) const {
	std::string rezultat = "";
	for (size_t i = 0; i < Interpreter::komande.size() - 1; i++) {
		rezultat += Interpreter::komande[i] + "\n";
	}
	return rezultat;
}