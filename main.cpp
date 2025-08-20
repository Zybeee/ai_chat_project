#include <iostream>      // for cout, cerr
#include <fstream>       // for ifstream
#include <vector>        // for std::vector
#include <string>        // for std::string
#include <sstream>       // for splitting lines into words
#include <algorithm>     // for std::remove_if, std::transform
#include <filesystem>    // for filesystem operations (C++17)
#include <cctype>        // for std::ispunct, std::tolower

// Function Declarations
std::vector<std::string> getFilesInDirectory(const std::string& directoryPath);
std::vector<std::string> loadText(const std::string& filename);
std::vector<std::string> tokenize(const std::string& line);

// Main Function
int main()
{
    std::string directory = "text_files"; // Directory containing text files
    std::vector<std::string> files = getFilesInDirectory(directory);
    std::vector<std::string> allWords;
    
    // Load and Process Each File Into allWords
    for (const std::string& filename : files)
    {
        std::vector<std::string> lines = loadText(filename);
        for (const std::string& line : lines)
        {
            std::vector<std::string> words = tokenize(line);
            allWords.insert(allWords.end(), words.begin(), words.end());
        }
    }

        // Open an output file
    std::ofstream outFile("output.txt");
    if (!outFile.is_open())
    {
        std::cerr << "Error creating output file!" << std::endl;
        return 1;
    }

    outFile << "Total words loaded: " << allWords.size() << "\n";
    
    for (const std::string& word : allWords)
    {
        outFile << word << "\n"; // Write each word to the file
    }

    outFile.close();
    std::cout << "Output written to output.txt" << std::endl;

    return 0;
}

// Get All Files In A Directory
std::vector<std::string> getFilesInDirectory(const std::string& directoryPath)
{
    std::vector<std::string> files;
   
    try
    {
        for (const auto& entry : std::filesystem::directory_iterator(directoryPath))
        {
            if (entry.is_regular_file())
            {
                files.push_back(entry.path().string());
            }
        }
    }
    catch (const std::filesystem::filesystem_error& ex)
    {
        std::cerr << "Error accessing directory: " << ex.what() << std::endl;
    }
   
    return files;
}

// Load Text From File
std::vector<std::string> loadText(const std::string& filename)
{
    std::vector<std::string> lines;
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        return lines;
    }
    std::string line;
    while (std::getline(file, line))
    {
        lines.push_back(line);
    }
    file.close();
    return lines;
}

// Tokenize Each Line Into Words
std::vector<std::string> tokenize(const std::string& line)
{
    std::vector<std::string> words;
    std::string word;
    std::stringstream ss(line);
    
    while (ss >> word)
    {
        // Remove punctuation from the word
        word.erase(std::remove_if(word.begin(), word.end(), [](char c) { 
            return std::ispunct(c); 
        }), word.end());
        
        // Convert to lowercase
        std::transform(word.begin(), word.end(), word.begin(), ::tolower);
        
        // Only add non-empty words
        if (!word.empty()) {
            words.push_back(word);
        }
    }
    
    return words;
}