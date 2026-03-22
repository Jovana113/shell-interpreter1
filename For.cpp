#include "For.h"
#include "Exception.h"
#include "PipelineExecutor.h"
#include "Parser.h"
#include "CommandFactory.h"
#include <sstream>
#include <fstream>

std::string For::processCommand(std::istream& in) const {
	std::string komanda = m_pc.args[0].value;
	std::string tekst = m_pc.args[1].value;
	std::vector<std::string> reci;
	std::string rec = "";
	for (size_t i = 0; i < tekst.size(); i++) {
		if (std::isspace(tekst[i])) {
			if(!rec.empty()){
				reci.push_back(rec);
				rec.clear();
			}
		}
		else {
			rec += tekst[i];
		}
	}
	if (!rec.empty()) reci.push_back(rec);
	std::string rezultat = "";
	for (const std::string& r : reci) {
		Parser parser;
		Pipeline p = parser.parseInput(komanda);
		std::ostringstream out;
		std::istringstream iss(r);
		auto command = CommandFactory::create(p.stages[0].command);
		command->execute(iss, out);
		rezultat += out.str() + "\n";
	}
	return rezultat;

}