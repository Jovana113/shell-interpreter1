#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <string>

struct Arg {
	std::string value;
	bool quoted;
};

struct ParsedCommand {
	std::string name;
	std::vector<std::string> options;
	std::vector<Arg> args;
};

struct RedirectionInfo {
	std::vector<Arg> cleanTokens;
	std::string inFile;
	std::string outFile;
	bool append = false;
};

struct Stage {
	ParsedCommand command;
	RedirectionInfo redirection;
};

struct Pipeline {
	std::vector<Stage> stages;
};

class Parser {
public:
	Parser() = default;
	~Parser() = default;

	static Pipeline parseInput(const std::string& line);

private:
	static std::vector<Arg> tokenize(const std::string& line);  //tokenize
	static bool isOperator(char c);
	static bool isWhitespace(char c);
	static void addTokenToList(std::string& curr, bool& currQuoted, std::vector<Arg>& tokens);
	static void addOperator(char c, size_t& i, const std::string& line, std::vector<Arg>& tokens);

	static std::vector<std::vector<Arg>> splitPipe(const std::vector<Arg>& tokens); //pipline parsing
	static bool isOperatorToken(const Arg& a);

	static RedirectionInfo parseRedirections(const std::vector<Arg>& stageTokens); //redirection parsing
	static bool isRedirectionOperator(const std::string& value);

	static ParsedCommand parseTokensToCommand(const std::vector<Arg>& tokens); //command parsing
	static void extractOptionsAndArgs(const std::vector<Arg>& tokens, ParsedCommand& pc);

	static void validatePipeline(const Pipeline& pipeline);
	static void validateLexical(const std::string& line);
	static bool isValidChar(char c);

};


#endif 

