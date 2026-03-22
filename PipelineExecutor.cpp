#include "PipelineExecutor.h"
#include "CommandFactory.h"
#include "Exception.h"
#include <iostream>
#include <fstream>

void PipelineExecutor::validateCommand(const Stage& stage, size_t stageIndex, bool isLastStage) {
    auto command = CommandFactory::create(stage.command);
    if (!command) {
        throw std::runtime_error("Unknown command: " + stage.command.name);
    }

    if (!command->readsInput() && !stage.redirection.inFile.empty()) {
        throw std::runtime_error("Komanda ne prihvata ulazni tok");
    }

    if (!command->writeOutput() && !stage.redirection.outFile.empty()) {
        throw std::runtime_error("Komanda ne prihvata izlazni tok");
    }

    if (!isLastStage && !command->writeOutput()) {
        throw std::runtime_error("Komanda ne moze biti pre pipe");
    }

    if (stageIndex > 0 && !command->readsInput()) {
        throw std::runtime_error("Komanda ne moze biti posle pipe");
    }

    
}

std::istream* PipelineExecutor::setupInputStreams(size_t stageIndex, const Stage& stage) {
    if (stageIndex == 0 && !stage.redirection.inFile.empty()) {
        m_fileIn = std::make_unique<std::ifstream>(stage.redirection.inFile);
        if (!m_fileIn->is_open()) {
            throw FileNotExist();
        }
        return dynamic_cast<std::istream*>(m_fileIn.get());;
    }
    else if (m_hasPipeIn) {
        m_pipeIn.clear();
        m_pipeIn.seekg(0); // seek get tj pomeri poziciju za citanje na nultu (vrati nazad)
        return &m_pipeIn;   // in pokazuje na stream koji sadrzi output prethodne komande
    }
    else {
        return &std::cin;   //prva komanda
    }
}

std::ostream* PipelineExecutor::setupOutputStreams(size_t stageIndex, const Stage& stage, bool last) {
    if (last) {
        if (!stage.redirection.outFile.empty()) {
            std::ios::openmode mode = std::ios::out;
            mode |= (stage.redirection.append ? std::ios::app : std::ios::trunc);
            m_fileOut = std::make_unique<std::ofstream>(stage.redirection.outFile, mode);
            if (!m_fileOut->is_open()) {
                throw FileCreateException();
            }
            return dynamic_cast<std::ostream*>(m_fileOut.get());

        }
        return nullptr; //poslednja komanda
    }
    return &m_pipeOut;
}

void PipelineExecutor::execute(const Pipeline& pipeline, std::ostream& defaultOut) {
    for (size_t i = 0; i < pipeline.stages.size(); i++) {
        const Stage& st = pipeline.stages[i];  //trenutna komanda, ne kopiramo i ne menjamo komadnu pa zato const i &
        bool last = (i == pipeline.stages.size() - 1);   //cekamo posledjnji, jer jedini on ne ide u cev nego na cout
        validateCommand(st, i, last);
        auto command = CommandFactory::create(st.command);
        std::istream* inputStream = setupInputStreams(i, st);
        std::ostream* outputStream = setupOutputStreams(i, st, last);
        if (outputStream == nullptr) {
            outputStream = &defaultOut;
        }
        command->execute(*inputStream, *outputStream);
        if (!last) {
            m_pipeIn.str(m_pipeOut.str());   //getter uzima sve sto je u output kao string
            m_pipeOut.str("");
            m_pipeOut.clear();
            m_hasPipeIn = true;   // kazemo da postoji prethodna komanda tj da nije vise prva
        }
    }
}



