#ifndef TRUNCATECOMMAND_H
#define TRUNCATE_COMMAND_H
#include "Command.h"

class TruncateCommand : public Command {
public:
	TruncateCommand(const ParsedCommand& pc) : Command(pc) {}
	~TruncateCommand() override = default;

	virtual bool readsInput() const { return false; }   //nema in a ne daje ni nikakav out
	virtual bool writeOutput() const { return false; }

protected:
	void validate() const override;
	std::string processCommand(std::istream& in) const override;

};


#endif
