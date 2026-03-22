#ifndef COMMAND_H
#define COMMAND_H
#include <string>
#include <istream>
#include <ostream>
#include "Parser.h"


class Command {
public:
	Command(const ParsedCommand& pc): m_pc(pc) {};   
	virtual ~Command() = default;

	virtual void execute(std::istream& in, std::ostream& out) const ;

	virtual bool readsInput() const { return true; }    //const da bi garantovali da ova metoda ne menja objekat komande
	virtual bool writeOutput() const { return true; }//public su jer ih zove interpreter

protected:
	ParsedCommand m_pc;
	virtual std::string processCommand(std::istream& in) const = 0;

	std::string getText(std::istream& in) const;
	std::string getInputText(std::istream& in) const;
	std::string getFileText(const std::string& path) const;

	static std::ostream* s_currentOut;
	static std::ostream& currentOut() { return *s_currentOut; }

	virtual void validate() const {}

	void writeToFile(const std::string& path, const std::string& text, bool append = false) const;

};

#endif 

