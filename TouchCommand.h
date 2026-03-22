#ifndef TOUCHCOMMAND_H
#define TOUCHCOMMAND_H
#include "Command.h"

class TouchCommand : public Command {
public:
	TouchCommand(const ParsedCommand& pc) : Command(pc) {}
	~TouchCommand() override = default;

	virtual bool readsInput() const { return false; }   //nema in a ne daje ni nikakav out
	virtual bool writeOutput() const { return false; }

protected:
	void validate() const override;
	std::string processCommand(std::istream& in) const override;
};


#endif
