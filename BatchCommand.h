#ifndef BATCHCOMMAND_H
#define BATCHCOMMAND_H
#include "Command.h"

class BatchCommand : public Command {
public:
	BatchCommand(const ParsedCommand& pc) : Command(pc) {}
	~BatchCommand() override = default;

	virtual bool readsInput() const { return false; }   //nema in

protected:
	std::string processCommand(std::istream& in) const override;
	void validate() const override;
};


#endif