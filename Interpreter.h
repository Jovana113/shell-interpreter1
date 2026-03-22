#ifndef INTERPRETER_H
#define INTERPRETER_H
#include <iostream>
#include "Parser.h"
#include <vector>

//singlton klasa

class Interpreter {
public:
	static Interpreter* Instance();
	void loop();
	void requestStop();
	void setPrompt(const std::string &p) { m_prompt = p; }
	void interpreterLine(const std::string& line, std::ostream& out = std::cout);
	static std::vector<std::string> komande;
	void setTempPrompt(const std::string& p) { m_tempPrompt = p; }
private:
	Interpreter();
	~Interpreter() = default;
	bool m_active;
	std::string m_prompt = "$ ";
	std::string m_tempPrompt = "";
	void printPrompt();
	void executePipeline(const Pipeline& p, std::ostream& defaultOut);
};

#endif 

