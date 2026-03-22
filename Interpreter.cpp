#include "Interpreter.h"
#include "Reader.h"
#include "PipelineExecutor.h"


Interpreter::Interpreter() {
	m_active = true;
}

Interpreter* Interpreter::Instance() {
	static Interpreter instance;
	return &instance;
}

void Interpreter::requestStop() {
	m_active = false;
}

void Interpreter::printPrompt() {
	if (!m_tempPrompt.empty()) {
		std::cout << m_tempPrompt << std::flush;
		m_tempPrompt = "";
	}
	else {
		std::cout << m_prompt << std::flush;
	}
}

std::vector<std::string> Interpreter::komande;

void Interpreter::loop() {
	ConsoleReader creader;
	while (m_active) {
		try {
			printPrompt();
			std::string line;
			if (!creader.getLine(line)) {   // EOF
				m_active = false;      
				break;
			}
			interpreterLine(line);
		}
		catch (const std::exception& e) {
			std::cout << e.what() << "\n";
		}
	}
}

void Interpreter::interpreterLine(const std::string& line, std::ostream& out) {
	komande.push_back(line);
	Parser parser;
	Pipeline p = parser.parseInput(line);
	if (p.stages.empty()) return;
	executePipeline(p, out);  
}


void Interpreter::executePipeline(const Pipeline& p, std::ostream& defaultOut) {
	PipelineExecutor executor;
	executor.execute(p, defaultOut);
}
