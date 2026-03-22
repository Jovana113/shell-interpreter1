#ifndef PIPELINEEXECUTOR_H
#define PIPELINEEXECUTOR_H
#include <iostream>
#include <sstream>
#include <memory>
#include "Parser.h"

class PipelineExecutor {
public:
	PipelineExecutor() = default;
	~PipelineExecutor() = default;

	void execute(const Pipeline& pipeline, std::ostream& defaultOut);
	 
private:
       std::stringstream m_pipeIn;           
       bool m_hasPipeIn = false;              
       std::unique_ptr<std::ifstream> m_fileIn;   
       std::unique_ptr<std::ofstream> m_fileOut;
       std::ostringstream m_pipeOut;

    std::istream* setupInputStreams(size_t stageIndex, const Stage& stage);
    std::ostream* setupOutputStreams(size_t stageIndex, const Stage& stage, bool isLastStage);
    void validateCommand(const Stage& stage, size_t stageIndex, bool last);
};

#endif
