#include "Parser.h"
#include "Exception.h"
#include <cctype>

Pipeline Parser::parseInput(const std::string& line) {
	Pipeline pipeline;
	validateLexical(line);
	std::vector<Arg> tokens = tokenize(line);
	if (tokens.empty()) {
		return pipeline;
	}
	std::vector<std::vector<Arg>> stages = splitPipe(tokens);  //razdvojimo po pipe znakovima
	for (const auto& stageToken : stages) {
		RedirectionInfo redirection = parseRedirections(stageToken);  //parsirano redirekciju
		ParsedCommand command = parseTokensToCommand(redirection.cleanTokens);  //parsirsamo komandu
		if (command.name.empty()) {
			throw ParseException("Greska: prazna komanda u pipeline-u!");
		}
		pipeline.stages.push_back(Stage{ command, redirection });
	}
	validatePipeline(pipeline);
	return pipeline;
}

bool Parser::isValidChar(char c) {
	unsigned char uc = static_cast<unsigned char>(c);
	if (std::isalnum(uc)) return true;
	if (c == ' ' || c == '\t') return true;
	if (c == '|' || c == '<' || c == '>' || c == '"') return true;
	if (c == '-' || c == '_' || c == '.' || c == '/' || c == '\\' || c == ':') return true;
	return false;
}

void Parser::validateLexical(const std::string& line) {
	std::vector<size_t> errorPositions;
	bool inQuotes = false;
	for (size_t i = 0; i < line.size(); i++) {
		char c = line[i];
		if (c == '"') {
			inQuotes = !inQuotes;
			continue;
		}
		if (inQuotes) continue;
		if (!isValidChar(c)) errorPositions.push_back(i);
	}
	if (!errorPositions.empty()) {
		std::string markers(line.size(), ' ');
		for (size_t pos : errorPositions) {
			markers[pos] = '^';
		}
		std::string errorMsg = "Error - unexpected characters:\n" + line + "\n" + markers;
		throw ParseException(errorMsg);
	}
}

std::vector<Arg> Parser::tokenize(const std::string& line) {
	std::vector<Arg> tokens;
	std::string curr;
	bool inQuoted = false;
	bool currQuoted = false;
	for (size_t i = 0; i < line.size(); i++) {
		unsigned char c = static_cast<unsigned char>(line[i]);
		if (c == '"') {
			inQuoted = !inQuoted;
			if (inQuoted && curr.empty()) {
				currQuoted = true;  //oznacimo da je to rec u navodnicima
			}
			continue; //preskocimo navodnik
		}
		if (!inQuoted) {
			if (isOperator(c)) {
				addTokenToList(curr, currQuoted, tokens);
				addOperator(c, i, line, tokens);
				continue;
			}
			if (isWhitespace(c)) {
				addTokenToList(curr, currQuoted, tokens);
				continue;
			}
		}
		curr.push_back(static_cast<char>(c));
	}
	addTokenToList(curr, currQuoted, tokens);
	if (inQuoted) {
		throw ParseException("Greska: nisu zatvoreni navodnici!");
	}
	return tokens;
}

bool Parser::isOperator(char c) {
	return (c == '|' || c == '<' || c == '>');
}

bool Parser::isWhitespace(char c) {
	return std::isspace(static_cast<unsigned char>(c));
}

void Parser::addTokenToList(std::string& curr, bool& currQuoted, std::vector<Arg>& tokens) {
	if (!curr.empty() || currQuoted) {
		tokens.push_back({ curr,currQuoted });
		curr.clear();
		currQuoted = false;
	}
}

void Parser::addOperator(char c, size_t& i, const std::string& line, std::vector<Arg>& tokens) {
	if (c == '>' && i + 1 < line.size() && line[i + 1] == '>') {
		tokens.push_back({ ">>", false });
		i++;
	}
	else {
		tokens.push_back({ std::string(1, static_cast<char>(c)), false });
	}
}

std::vector<std::vector<Arg>> Parser:: splitPipe(const std::vector<Arg>& tokens) {
	std::vector<std::vector<Arg>> stages;
	std::vector<Arg> curr;
	for (const Arg& t : tokens) {
		if (t.value == "|" && !t.quoted) {
			if (curr.empty()) {
				throw ParseException("Greska: pipe mora imati komandu pre sebe!");
			}
			stages.push_back(curr);
			curr.clear();
		}
		else {
			curr.push_back(t);
		}
	}
	if (curr.empty()) {   //pipe na kraju ne moze
		throw ParseException("Greska: pipe bez komande na kraju!");
	}

	stages.push_back(curr);
	return stages;
}

bool Parser::isRedirectionOperator(const std::string& value) {
	return value == "<" || value == ">" || value == ">>";
}

bool Parser:: isOperatorToken(const Arg& a) {
	return !a.quoted && (a.value == "|" || a.value == "<" || a.value == ">" || a.value == ">>");
}

RedirectionInfo Parser::parseRedirections(const std::vector<Arg>& stageTokens)  {
	RedirectionInfo info;
	bool redirStarted = false;
	for (size_t i = 0; i < stageTokens.size(); i++) {
		const Arg& token = stageTokens[i];
		if (!token.quoted && isRedirectionOperator(token.value)) {
			redirStarted = true;
			if (i + 1 >= stageTokens.size()) {  //mora da postoji token posle operatora
				throw ParseException("Greska: ocekuje se ime fajla posle redirekcije!");
			}
			const Arg& filetok = stageTokens[i + 1];
			if (isOperatorToken(filetok)) {
				throw ParseException("Greska: ocekuje se ime fajla, a ne operator!");
			}
			if (token.value == "<") {
				if (!info.inFile.empty()) {
					throw ParseException("Greska: dupla redirekcija ulaza!");   // dupli input redirect
				}
				info.inFile = filetok.value;
			}
			else {
				if (!info.outFile.empty()) {
					throw ParseException("Greska: dupla redirekcija izlaza!");   //dupli output redirect
				}
				info.outFile = filetok.value;
				info.append = (token.value == ">>");
			}
			i += 1; //preskoci operator i filename
			continue;
		}
		//obican token
		if (redirStarted) {
			throw ParseException("Greska: redirekcija mora biti na kraju komande!");
		}
		info.cleanTokens.push_back(token);
	}
	if (info.cleanTokens.empty()) {
		throw ParseException("Greska: ocekuje se komanda!");
	}
	return info;
}

ParsedCommand Parser::parseTokensToCommand(const std::vector<Arg>& tokens) {
	ParsedCommand pc;
	if (tokens.empty()) {
		return pc;
	}
	pc.name = tokens[0].value;
	if (tokens.size() > 1) {
		extractOptionsAndArgs(tokens, pc);   //ostalu su opcije i argumenti
	}
	return pc;
}

void Parser::extractOptionsAndArgs(const std::vector<Arg>& tokens, ParsedCommand& pc) {
	if (pc.name == "tr") {   //jer se jedina razlikuje
		for (size_t i = 1; i < tokens.size(); i++) {
			const std::string& t = tokens[i].value;
			bool quoted = tokens[i].quoted;
			pc.args.push_back(Arg{ t, quoted });
		}
		return;
	}
	bool options_done = false;
	for (size_t i = 1; i < tokens.size(); i++) { //jer mozemo imati vise opcija npr time -h -m i pocinjemo od 1 jer je nula name
		const std::string& t = tokens[i].value;
		bool quoted = tokens[i].quoted;
		if (!t.empty() && t[0] == '-' && !quoted && !options_done) {
			pc.options.push_back(t);
		}
		else {
			options_done = true;
			pc.args.push_back(Arg{ t, quoted });
		}
	}
}

void Parser::validatePipeline(const Pipeline& pipeline) {
	for (size_t i = 0; i < pipeline.stages.size(); i++) {
		if (i != 0 && !pipeline.stages[i].redirection.inFile.empty()) {
			throw ParseException("Greska: redirekcija ulaza dozvoljena samo kod prve komande u pipe-u!");
		}
		if (i != pipeline.stages.size() - 1 && !pipeline.stages[i].redirection.outFile.empty()) {
			throw ParseException("Greska: redirekcija izlaza dozvoljena samo kod poslednje komande u pipe-u!");
		}
	}
}