#pragma once
#include <SDL3/SDL.h>

std::string getLocalPath();

std::string getFontDir();

bool initAppFiles( const std::string& localPath );

std::pair<bool, std::string> getFileLine( const std::string& fileName, const size_t& lineTarget );

std::tuple<bool, size_t, size_t> searchUsersFile( const std::string& userName );

bool confirmTargetLine( const std::string& fileName, const size_t& lineTarget, const std::string& searchTarget );

bool updateFileLine( const std::string& fileName, const size_t& lineTarget, const std::string& lineContent );

size_t getUserCount();
