#include <SDL3/SDL.h>
#include <filesystem>
#include <string>
#include <iostream>
#include <tuple>
#include <fstream>


std::string getLocalPath() {

    std::string localPath{ SDL_GetBasePath() };
    localPath.pop_back();

    const size_t pos{ localPath.find_last_of("/") };

    const std::string parentPath{ localPath.substr( 0, pos ) };
    const std::string localDir{ localPath.substr( pos, localPath.length() ) };

    if ( localDir == "/build" ){
        localPath = parentPath + "/src/";
    }
    else if ( localDir == "/src" ){
        localPath = parentPath + localDir + "/";
    }
    else {
        std::cout << "Invalid execution directory!" << std::endl;
        SDL_Event quitEvent{ .type = SDL_EVENT_QUIT };
        SDL_PushEvent(&quitEvent);
    }

    return localPath;

}

bool initAppFiles( const std::string& localPath ) {

    bool verifySys{false};
    int checkSys{0};

    //  1
    if ( !std::filesystem::exists( localPath + "sys" ) ){
        if ( !std::filesystem::create_directory( localPath + "sys" ) ){
            return verifySys;
        }
        else {
            checkSys++;
        }
    }
    else {
        checkSys++;
    }

     std::ofstream checkUsersFile{ localPath + "sys/users.txt", std::ios::app };

    //  2
    if ( checkUsersFile.is_open() ){
        checkSys++;
        checkUsersFile.close();
    }
    else {
        return verifySys;
    }

    std::ofstream checkUsersPinsFile{ localPath + "sys/user-pins.txt", std::ios::app };

    //  3
    if ( checkUsersPinsFile.is_open() ){
        checkSys++;
        checkUsersPinsFile.close();
    }
    else {
        return verifySys;
    }

    //  4
    if ( !std::filesystem::exists( localPath + "users" ) ){
        if ( !std::filesystem::create_directory( localPath + "users" ) ){
            return verifySys;
        }
        else {
            checkSys++;
        }
    }
    else {
        checkSys++;
    }
   
    if ( checkSys == 4 ){
        verifySys = true;
    }

    return verifySys;

}



std::tuple<bool, size_t, size_t> searchUsersFile( const std::string& userName ){

    bool foundUser{false};
    std::string line{};
    size_t lineNum{};
    size_t lineTotal{};

    std::ifstream searchFile{ getLocalPath() + "sys/users.txt" };

    if ( searchFile.is_open() ){
        while ( getline( searchFile, line) ){
            if ( line.find( userName) != std::string::npos ){
                lineNum = lineTotal;
                foundUser = true;
            }
            lineTotal++;
        }
        searchFile.close();
    }

    return { foundUser, lineNum, lineTotal };


}

std::pair<bool, std::vector<std::string>> getFile( const std::string& fileName ){

    bool gotFile{false};

    std::string line{};

    std::vector<std::string> fileLines{};

    std::ifstream getFile{ getLocalPath() + "sys/" + fileName };

    if ( getFile.is_open() ){
        while ( getline( getFile, line ) ){
            fileLines.push_back(line);
        }
        getFile.close();
        gotFile = true;
    }

    return { gotFile, fileLines };
}

bool confirmTargetLine( const std::string& fileName, const size_t& lineTarget, const std::string& searchTarget ){

    bool confirmSearch{false};

    auto[gotFile, fileLines]{getFile(fileName)};

    if ( gotFile == true ){

        for ( size_t i = 0; i < fileLines.size(); i++ ){
            if ( i == lineTarget && fileLines[i] == searchTarget ){
                confirmSearch = true;
                break;
            }
        }
    }

    return confirmSearch;

}

bool updateFileLine( const std::string& fileName, const size_t& lineTarget, const std::string& lineContent ){

    bool confirmLineUpdate{false};


    auto[gotFile, fileLines]{getFile(fileName)};

    if ( gotFile == true ){
        if ( lineTarget < fileLines.size() ){
            fileLines[lineTarget] = lineContent;
        }
        else{
            fileLines.push_back(lineContent);
        }
    }
    else {
        return confirmLineUpdate;
    }

    std::ofstream updateFile{ getLocalPath() + "sys/" + fileName };

    if ( updateFile.is_open() ){
        for ( size_t i = 0; i < fileLines.size(); i++ ){
            updateFile << fileLines[i] + "\n";
        }
        updateFile.close();
        confirmLineUpdate = true;
    }

    return confirmLineUpdate;

}

std::pair<bool, std::string> getFileLine( const std::string& fileName, const size_t& lineTarget ){

    bool gotLine{false};

    std::string line{};

    auto[gotFile, fileLines]{getFile(fileName)};

    if ( gotFile == true ){
        if ( lineTarget < fileLines.size() && !fileLines[lineTarget].empty() ){
            line = fileLines[lineTarget];
            gotLine = true;
        }
    }

    return {gotLine, line};

}

std::string getFontDir() {

    const std::string OS{ SDL_GetPlatform() };
    std::string fontDir{};

    if ( OS == "Windows" ){
        //  fontDir = ;
    }

    else if ( OS == "Linux" ){
        fontDir = "/usr/share/fonts/";
    }

    else if ( OS == "macOS" ){
        std::cout << "Running on " << OS << std::endl;
        fontDir = "/System/Library/Fonts/";
    }

    return fontDir;

}

size_t getUserCount() {

    size_t userCount{};

    auto[gotFile, fileLines]{getFile( "users.txt" ) };

    if ( gotFile == true ){
        userCount = fileLines.size();
    }

    return userCount;

}
