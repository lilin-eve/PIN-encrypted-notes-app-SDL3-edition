#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include "ErrorHandling.h"
#include "TextSettings.h"

class HeaderText {
    public:
    HeaderText( const SDL_FRect& textRect, const float& headerWidth, const std::string& textContent )
    : headerRect{textRect},
    headerWidth{headerWidth},
    headerContent{textContent}
    {
        using namespace TextSettings;
        headerFont = TTF_OpenFont( headerFontPath.c_str(), headerSize );
        if (!headerFont){
            #ifdef ERROR_LOGGING
            checkSDLError( " opening header text font " );
            #endif
        }
    }

    void render( SDL_Renderer* appRenderer ){

        if ( !loadHeaderText( appRenderer ) ){
            SDL_Event appQuit{ .type = SDL_EVENT_QUIT };
            SDL_PushEvent(&appQuit);
        }

        SDL_RenderTexture( appRenderer, headerText, nullptr, &headerRect );

    }

    void handleEvent( SDL_Event& event ){

    }

    bool loadHeaderText( SDL_Renderer* appRenderer ) {
        
        bool loadedText{false};
        int textChecks{0};

        SDL_Surface* textSurface{ TTF_RenderText_Blended_Wrapped( headerFont, headerContent.c_str(), headerContent.length(), headerColor, headerWidth )};
        if ( !textSurface ){
            #ifdef ERROR_LOGGING
            checkSDLError( " creating header text surface " );
            #endif
            return loadedText;
        }
        else textChecks++;

        headerRect.w = textSurface->w;

        headerRect.h = textSurface->h;

        headerText = SDL_CreateTextureFromSurface( appRenderer, textSurface );
        if ( !headerText ){
            #ifdef ERROR_LOGGING
            checkSDLError( " creating text texture from text surface " );
            #endif
        }
        else textChecks++;

        SDL_DestroySurface(textSurface);

        if ( textChecks == 2 ){
            loadedText = true;
        }

        return loadedText;

    }

    void setHeaderText( const std::string& newHeaderText ){

        headerContent = newHeaderText;

    }

    ~HeaderText(){
        if ( headerText && headerFont && TTF_WasInit() != 0 ){
            SDL_DestroyTexture( headerText );
            TTF_CloseFont( headerFont);
        }
    }

    private:
    SDL_FRect headerRect;

    SDL_Texture* headerText;
    TTF_Font* headerFont;

    std::string headerContent;

    float headerSize{TextSettings::headerTextSize};
    float headerWidth;

    SDL_Color headerColor{TextSettings::headerTextColor};
    
};
