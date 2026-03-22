#ifndef READER_H
#define READER_H
#include <string>
#include <fstream>


class Reader {
public:
	Reader() = default;
	virtual ~Reader() = default;

	virtual bool getLine(std::string& line);

protected:
	virtual int getChar() = 0;

};


class FileReader : public Reader {
public:
	FileReader(const std::string& path);
	~FileReader() override = default;

protected:
	int getChar() override;

private:
	std::ifstream m_in;

};

class ConsoleReader : public Reader {
public:
	ConsoleReader() = default;
	~ConsoleReader() override =  default ;

protected:
	int getChar() override;
};

#endif

