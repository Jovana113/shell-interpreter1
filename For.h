#pragma once
#include "Command.h"

class For : public Command {
public:
	For(const ParsedCommand& pc) : Command(pc) {}
	~For() override = default;

	bool readsInput() const override { return false; }

protected:
	//void validate() const override;
	std::string processCommand(std::istream& in) const override;

};
