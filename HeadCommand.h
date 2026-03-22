#ifndef HEADCOMMAND_H
#define HEADCOMMAND_H
#include "Command.h"

class HeadCommand : public Command {
public:
	HeadCommand(const ParsedCommand& pc) : Command(pc) {}
	~HeadCommand() override = default;

protected:
	void validate() const override;
	std::string processCommand(std::istream& in) const override;
private:
	std::string getFirstLines(const std::string& text, int lines) const;
};

#endif
