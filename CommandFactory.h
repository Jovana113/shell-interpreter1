#ifndef COMMANDFACTORY_H
#define COMMANDFACTORY_H
#include "Command.h"
//#include "Parser.h" jer vec imamo preko command.h
#include <memory>

class CommandFactory {
public:
	CommandFactory() = default;
	~CommandFactory() = default;
	static std::unique_ptr<Command> create(const ParsedCommand& pc);

};

#endif

