#ifndef ECHOCOMMAND_H
#define ECHOCOMMAND_H
#include "Command.h"

class EchoCommand : public Command {
public:
	EchoCommand(const ParsedCommand& pc) : Command(pc) {}
	~EchoCommand() override = default;

protected:
	void validate() const override;
	std::string processCommand(std::istream& in) const override;
};


#endif
