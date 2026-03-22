#ifndef TRCOMMAND_H
#define TRCOMMAND_H
#include "Command.h"

class TrCommand : public Command {
public:
	TrCommand(const ParsedCommand& pc) : Command(pc) {};
	~TrCommand() override = default;

protected:
	void validate() const override;
	std::string processCommand(std::istream& in) const override;

private:
	std::string getTextInput(std::istream& in) const;
	std::string getWithValue() const;
	std::string replaceText(std::string& text, std::string& wath, std::string& with) const;
};


#endif
