#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "ErrorHandling.h"
#include "TextSettings.h"

class Button {
    public:
    Button( const SDL_FRect& buttonRect, const std::string& buttonText )
    : button{buttonRect},
    textContent{buttonText}
    {
        using namespace TextSettings;
        buttonFont = TTF_OpenFont(buttonFontPath.c_str(), buttonTextSize);
        if (!buttonFont){
            #ifdef ERROR_LOGGING
            checkSDLError( " opening text font( TTF_OpenFont() ) ");
            #endif
        }
    }

    //  virtual ~Button() = default;

    virtual void render( SDL_Renderer* appRenderer ) {

        if ( !loadButtonText(appRenderer) ){
            SDL_Event appQuit{ .type = SDL_EVENT_QUIT };
            SDL_PushEvent(&appQuit);
        }

        auto[ r, g, b, a ]{ hover ? hoverColor : normColor };

        SDL_SetRenderDrawColor( appRenderer, r, g, b, a );

        SDL_RenderFillRect( appRenderer, &button );

        SDL_RenderTexture( appRenderer, buttonText, nullptr, &textRect );

    }

    bool loadButtonText( SDL_Renderer* appRenderer ){

        bool loadedText{false};
        int textChecks{0};

        using namespace TextSettings;
        if ( !hover ){
            textColor = buttonNormTextColor;
        }
        else {
            textColor = buttonHoverTextColor;
        }

        TTF_SetFontWrapAlignment( buttonFont, TTF_HORIZONTAL_ALIGN_LEFT );

        SDL_Surface* textSurface{ TTF_RenderText_Blended_Wrapped( buttonFont, textContent.c_str(), textContent.length(), textColor, button.w ) };
        if ( !textSurface ){
            #ifdef ERROR_LOGGING
            checkSDLError( " creating text surface " );
            #endif
        }
        else textChecks++;

        textRect.w = textSurface->w;
        textRect.h = textSurface->h;

        buttonText = SDL_CreateTextureFromSurface( appRenderer, textSurface );
        if ( !buttonText ){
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

    void setHover( const bool& hovering ){
        hover = hovering;
    }

    bool queryHovering() const {
        return hover;
    }

    SDL_FRect getRect() const {
        return button;
    }

    void setRect( const float& x, const float& y, const float& w, const float& h ){

        button.x = x;
        button.y = y;
        button.w = w;
        button.h = h;

    }

    void setNormColor( const SDL_Color& newColor ){
        normColor = newColor;
    }  

    void setHoverColor( const SDL_Color& newColor ){
        hoverColor = newColor;
    }

    bool isOverRect( const float& x, const float& y ){

        bool overRect{false};

        if ( x < button.x ) overRect = false;

        else if ( x > button.x + button.w ) overRect = false;

        else if ( y < button.y ) overRect = false;

        else if ( y > button.y + button.h ) overRect = false;

        else overRect = true;

        return overRect;

    }

    virtual ~Button(){
        if ( buttonText && buttonFont && TTF_WasInit() != 0 ){
            SDL_DestroyTexture(buttonText);
            TTF_CloseFont(buttonFont);
        }
    }

    private:

    SDL_FRect button;
    SDL_FRect textRect{button};

    SDL_Texture* buttonText;
    TTF_Font* buttonFont;
    std::string textContent;

    SDL_Color textColor;

    SDL_Color normColor{ 0, 0, 255, 255 };
    SDL_Color hoverColor{ 0, 255, 0, 255 };

    bool hover{false};

    //  bool clicked{false};

    bool isMouseHovering{false};

};
