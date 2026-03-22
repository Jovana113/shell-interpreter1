#ifndef WCCOMMAND_H
#define WCCOMMAND_H
#include "Command.h"


class WcCommand : public Command {
public:
	WcCommand(const ParsedCommand& pc) : Command(pc) {}
	~WcCommand() override = default;
protected:
	void validate() const override;
	std::string processCommand(std::istream& in) const override;
private:
	int count(const std::string& text) const;
};


#endif
