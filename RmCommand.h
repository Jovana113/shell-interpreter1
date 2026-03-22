#ifndef RMCOMMAND_H
#define RMCOMMAND_H
#include "Command.h"

class RmCommand : public Command {
public:
	RmCommand(const ParsedCommand& pc) : Command(pc) {}
	~RmCommand() override = default;

	virtual bool readsInput() const { return false; }   //nema in a ne daje ni nikakav out
	virtual bool writeOutput() const { return false; }

protected:
	void validate() const override;
	std::string processCommand(std::istream& in) const override;
};

#endif
