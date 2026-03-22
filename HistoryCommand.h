#pragma once
#include "Command.h"

class HistoryCommand : public Command {
public:
	HistoryCommand(const ParsedCommand& pc) : Command(pc) {}
	~HistoryCommand() override = default;

	bool readsInput() const override { return false; }
protected:
	//void validate() const override;
	std::string processCommand(std::istream& in) const override;

};