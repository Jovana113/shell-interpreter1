#ifndef PROMPTCOMMAND_H
#define PROMPTCOMMAND_H
#include "Command.h"

class PromptCommand : public Command {
public:
	PromptCommand(const ParsedCommand& pc) : Command(pc) {}
	~PromptCommand() override = default;

	virtual bool readsInput() const { return false; }   //nema in a ne daje ni nikakav out
	virtual bool writeOutput() const { return false; }

protected:
	void validate() const override;
	std::string processCommand(std::istream& in) const override;

};

#endif

