#ifndef EXCEPTION_H
#define EXCEPTION_H
#include <stdexcept>

class FileNotExist : public std::runtime_error {
public:
	FileNotExist() : std::runtime_error("Greska! Fajl ne postoji!") {};
};

class FileCreateException : public std::runtime_error {
public:
	FileCreateException() : std::runtime_error("Fajl ne moze da se napravi!") {};

};

class ParseException : public std::runtime_error {
public:
	ParseException() : std::runtime_error( "Greska pri parsiranju!") {}
	ParseException(const std::string& msg) : std::runtime_error(msg) {}
};

class FileExist : public std::runtime_error {
public:
	FileExist() : std::runtime_error("Greska! Fajl vec postoji!") {};
};

class CommandError : public std::runtime_error {
public:
	CommandError(const std::string& msg) : std::runtime_error(msg) {};
};

class InvalidOption : public CommandError {
public:
	InvalidOption(const std::string& msg) : CommandError(msg) {};
};

class WrongArgumentCount : public CommandError {
public:
	WrongArgumentCount(const std::string& msg) : CommandError(msg) {};
};

class InvalidArgument : public CommandError {
public:
	InvalidArgument(const std::string& msg) : CommandError(msg) {};
};

class InvalidCommand : public CommandError {
public:
	InvalidCommand(const std::string& msg) : CommandError(msg) {};
};

class MissingOption : public CommandError {
public:
	MissingOption(const std::string& msg) : CommandError(msg) {};
};

#endif
