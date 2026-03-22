#ifndef DATECOMMAND_H
#define DATECOMMAND_H
#include "Command.h"


class DateCommand : public Command {
public:
	DateCommand(const ParsedCommand& pc) : Command(pc) {}
	~DateCommand() override = default;

	virtual bool readsInput() const override { return false; }   // isti slucaj kao za time

protected:
	std::string processCommand(std::istream& in) const override;

};

#endif