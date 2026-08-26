#include "projFiles\Validator.h"
#include "projFiles\HashSet.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>

namespace
{
void removeCarriageReturn(std::string& line)
{
    // std::getline removes '\n', but '\r' may remain in CRLF files.
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }
}

int processFile(
    const char* inputFileName,
    const char* outputFileName)
{
    std::ifstream inputFile(inputFileName);

    if (!inputFile.is_open())
    {
        std::cerr
            << "Error: could not open input file '"
            << inputFileName
            << "'.\n";
        std::cin.get();
        return 1;
    }

    std::ofstream outputFile(outputFileName);

    if (!outputFile.is_open())
    {
        std::cerr
            << "Error: could not open output file '"
            << outputFileName
            << "'.\n";
        std::cin.get();
        return 1;
    }

    StringHashSet uniqueValues;

    if (!uniqueValues.isInitialized())
    {
        std::cerr
            << "Error: could not initialize the custom hash table.\n";
        std::cin.get();
        return 1;
    }

    std::string line;

    std::size_t lineNumber = 0;
    std::size_t uniqueValidCount = 0;
    std::size_t duplicateCount = 0;
    std::size_t invalidCount = 0;

    while (std::getline(inputFile, line))
    {
        ++lineNumber;

        removeCarriageReturn(line);

        if (!DateTimeValidator::isValid(line))
        {
            ++invalidCount;
            continue;
        }

        const StringHashSet::InsertResult insertResult =
            uniqueValues.insert(line);

        if (insertResult == StringHashSet::InsertResult::Error)
        {
            std::cerr
                << "Error: memory allocation failed while processing line "
                << lineNumber
                << ".\n";
            std::cin.get();
            return 1;
        }

        if (insertResult == StringHashSet::InsertResult::AlreadyExists)
        {
            ++duplicateCount;
            continue;
        }

        outputFile << line << '\n';

        if (!outputFile)
        {
            std::cerr
                << "Error: failed while writing to output file '"
                << outputFileName
                << "'.\n";
            std::cin.get();
            return 1;
        }

        ++uniqueValidCount;
    }

    if (!inputFile.eof())
    {
        std::cerr
            << "Error: failed while reading input file '"
            << inputFileName
            << "'.\n";
        std::cin.get();
        return 1;
    }

    outputFile.flush();

    if (!outputFile)
    {
        std::cerr
            << "Error: failed to flush output file '"
            << outputFileName
            << "'.\n";
        std::cin.get();
        return 1;
    }

    std::cout
        << "Processing completed successfully.\n"
        << "Unique valid values : " << uniqueValidCount << '\n'
        << "Duplicate values    : " << duplicateCount << '\n'
        << "Invalid values      : " << invalidCount << '\n';

    return 0;
}
}


int main(int argc, char **argv)
{
	if (argc != 3)
    {
        std::cerr
            << "Usage: "
            << argv[0]
            << " <input-file> <output-file>\n";
        std::cin.get();
        return 1;
    }

    return processFile(argv[1], argv[2]);
}
