#ifndef TIMECOMMAND_H
#define TIMECOMMAND_H
#include "Command.h"

class TimeCommand : public Command {
public:
	using Command::Command;
	~TimeCommand() override = default;

	bool readsInput() const override { return false; }   // posto komanda ne zavisi uopste od in

protected:
	std::string processCommand(std::istream& in) const override;

};

#endif

