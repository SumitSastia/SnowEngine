#include "fileUtils.h"

#include "assert.h"
#include "stringUtils.h"

#include <fstream>
#include <sstream>
#include <filesystem>

std::string loadFile(const std::string& path) {

    std::ifstream file(path);

    SNOW_ASSERT (
        file,
        std::string("FAILED TO OPEN SHADER FILE!\n") + path
    )

    std::stringstream ss;
    ss << file.rdbuf();

    return ss.str();
}

std::string loadFilePreprocess(const std::string& path) {

    std::string src = loadFile(path);

    std::stringstream input(src);
    std::stringstream output;

    std::string line;

    // Replacing #include
    while (std::getline(input, line)) {
        
        if (line.find("#include") != std::string::npos) {
            
            size_t temp1 = line.find("<");
            size_t temp2 = line.find(">");

            // Extracting header name
            std::string headerName = line.substr(temp1 + 1, temp2 - temp1 - 1);

            // Header filePath
            // std::filesystem::path headerPath = std::filesystem::weakly_canonical(std::filesystem::path(path).parent_path() / headerName);

            // std::cout << "Preprocessing: " << path << '\n';
            // std::cout << "Header: " << headerPath << std::endl;

            // const std::string headerPathStr = headerPath.string();

            std::string headerPathStr = getParentPath(path) + headerName;
            std::string header_str = loadFile(headerPathStr.c_str());

            output << header_str << '\n';
        }
        else {
            output << line << '\n';
        }
    }

    return output.str();
}

// bool writeFile(const std::string& path, const std::string& content) {

//     std::ofstream file(path);

//     SNOW_ASSERT (
//         !file.is_open(),
//         std::string("UNABLE TO WRITE TO THE FILE:\n") + path
//     )

//     file << content;

//     return file.good();
// }