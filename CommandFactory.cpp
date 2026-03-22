#include "CommandFactory.h"
#include "TimeCommand.h"
#include "DateCommand.h"
#include "WcCommand.h"
#include "EchoCommand.h"
#include "TouchCommand.h"
#include "TrCommand.h"
#include "TruncateCommand.h"
#include "HeadCommand.h"
#include "BatchCommand.h"
#include "RmCommand.h"
#include "PromptCommand.h"
#include "HistoryCommand.h"
#include "For.h"
#include <functional>
#include <unordered_map>

using MakeCmds = std::function<std::unique_ptr<Command>(const ParsedCommand& pc)>;

static const std::unordered_map<std::string, MakeCmds> MapCmds = {
	{"time", [](const ParsedCommand& pc) {return std::make_unique<TimeCommand>(pc); }},
	{"date", [](const ParsedCommand& pc) {return std::make_unique<DateCommand>(pc); }},
	{"echo", [](const ParsedCommand& pc) {return std::make_unique<EchoCommand>(pc); }},
	{"wc", [](const ParsedCommand& pc) {return std::make_unique<WcCommand>(pc); }},
	{"batch", [](const ParsedCommand& pc) {return std::make_unique<BatchCommand>(pc); }},
	{"touch", [](const ParsedCommand& pc) {return std::make_unique<TouchCommand>(pc); }},
	{"tr", [](const ParsedCommand& pc) {return std::make_unique<TrCommand>(pc); }},
	{"rm", [](const ParsedCommand& pc) {return std::make_unique<RmCommand>(pc); }},
	{"truncate", [](const ParsedCommand& pc) {return std::make_unique<TruncateCommand>(pc); }},
	{"head", [](const ParsedCommand& pc) {return std::make_unique<HeadCommand>(pc); }},
	{"prompt", [](const ParsedCommand& pc) {return std::make_unique<PromptCommand>(pc); }},
	{"history", [](const HistoryCommand& pc) {return std::make_unique<HistoryCommand>(pc); }},
	{"foreach", [](const For& pc) {return std::make_unique<For>(pc); }},
}; 


std::unique_ptr<Command> CommandFactory::create(const ParsedCommand& pc){
	auto it = MapCmds.find(pc.name);
	if (it == MapCmds.end()) return nullptr;
	return it->second(pc);
}

