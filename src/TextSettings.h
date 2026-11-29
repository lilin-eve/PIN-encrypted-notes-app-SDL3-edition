#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "SystemFiles.h"

#include <string>

namespace TextSettings {

    inline std::string fontPath{ getFontDir() };


    inline std::string buttonFontName{ "Monaco.ttf" };

    inline std::string buttonFontPath{ fontPath + buttonFontName };

    inline float buttonTextSize{ 17.5f };

    inline SDL_Color buttonNormTextColor{ 255, 0, 0, 255 };

    inline SDL_Color buttonHoverTextColor{ 150, 0, 250, 255 };

    //  TTF_Font* font = TTF_OpenFont( baseFontPath.c_str(), textSize );


    inline std::string inputFontName{ "Monaco.ttf" };

    inline std::string inputFontPath{ fontPath + inputFontName };

    inline float inputTextSize{ 25.0f };

    inline SDL_Color inputNormTextColor{ 0, 0, 0, 255 };

    
    inline std::string headerFontName{ "Monaco.ttf" };

    inline std::string headerFontPath{ fontPath + headerFontName };

    inline float headerTextSize{ 17.5f };

    inline SDL_Color headerTextColor{ 0, 0, 255, 255 };

}

