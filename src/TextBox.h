#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

#include "ErrorHandling.h"
#include "Menu.h"
#include "SearchUser.h"
#include "TextSettings.h"


class TextBox {
    public:
    TextBox( const SDL_FRect& boxRect )
    : textBoxRect{boxRect} 
    {
        using namespace TextSettings;
        inputFont = TTF_OpenFont( inputFontPath.c_str(), inputTextSize );
        if (!inputFont){
            #ifdef ERROR_LOGGING
            checkSDLError( " opening textbox font TTF_OpenFont()." );
            #endif
        }
    }

    void render( SDL_Renderer* appRenderer ){

        if ( !loadInputText(appRenderer) ){
            SDL_Event appQuit{ .type = SDL_EVENT_QUIT };
            SDL_PushEvent(&appQuit);
        }

        auto[ r, g, b, a ]{ input ? hoverColor : normColor };

        SDL_SetRenderDrawColor( appRenderer, r, g, b, a );

        SDL_RenderFillRect( appRenderer, &textBoxRect );

        SDL_RenderTexture( appRenderer, inputBox, nullptr, &inputRect );

    }

    bool loadInputText( SDL_Renderer* appRenderer ){

        bool loadedText{false};
        int textChecks{0};

        using namespace TextSettings;
        
        textColor = inputNormTextColor;

        SDL_Surface* textSurface{ TTF_RenderText_Blended( inputFont, inputText.c_str(), inputText.length(), textColor )};
        if (!textSurface){
            #ifdef ERROR_LOGGING
            checkSDLError( "creating text surface " );
            #endif
        }
        else textChecks++;

        inputRect.w = textSurface->w;
        inputRect.h = textSurface->h;


        inputBox = SDL_CreateTextureFromSurface( appRenderer, textSurface );
        if (!inputBox) {
            #ifdef ERROR_LOGGING
            checkSDLError( "creating text texture from text surface " );
            #endif
        }
        else textChecks++;

        SDL_DestroySurface(textSurface);

        if ( textChecks == 2 ){
            loadedText = true;
        }

        return loadedText;

    }

    void handleEvent( const SDL_Event& event, SDL_Window* appWindow ){

        if ( input == true ){
            
            if ( event.type == SDL_EVENT_TEXT_INPUT ){
                std::cout << "receiving text." << std::endl;
                std::cout << "text : " << event.text.text << std::endl;
                //  inputText += event.text.text;
                inputText.pop_back();
                inputText.pop_back();
                inputText += event.text.text;
                inputText += " |";
            }

            else if ( event.type == SDL_EVENT_KEY_DOWN ){
                if ( event.key.key == SDLK_BACKSPACE && inputText != " |" ){
                    inputText.pop_back();
                    inputText.pop_back();
                    inputText.pop_back();
                    inputText += " |";
                }
                else if ( event.key.key == SDLK_RETURN && inputText != " |" ) clicked = true;
            }

        }
        else {

            if ( event.type == SDL_EVENT_MOUSE_MOTION ){
                hover = isOverRect( event.motion.x, event.motion.y );
            }
            if ( event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ){
                if ( hover == true && event.button.button == SDL_BUTTON_LEFT ) clicked = true;
            }

        }

    }

    bool querySubmit() const {
        return submit;
    }

    bool queryClicked() const {
        return clicked;
    }

    void unClick() {
        clicked = false;
        submit = false;
    }

    void clearTextBox() {
        inputText = " |";
    }

    void startTextInput( SDL_Window* appWindow ) {
        SDL_StartTextInput(appWindow);
        input = true;
    }

    void endTextInput( SDL_Window* appWindow ){
        SDL_StopTextInput(appWindow);
        input = false;
    }

    std::string getInputText() {

        std::string input{inputText};

        input.pop_back();
        input.pop_back();

        return input;
    }

    bool isOverRect( const float& x, const float& y ){

        bool overRect{false};

        if ( x < textBoxRect.x ) overRect = false;

        else if ( x > textBoxRect.x + textBoxRect.w ) overRect = false;

        else if ( y < textBoxRect.y ) overRect = false;

        else if ( y > textBoxRect.y + textBoxRect.h ) overRect = false;

        else overRect = true;

        return overRect;

    }

    ~TextBox() {
        if ( inputBox && inputFont && TTF_WasInit() != 0 ){
            SDL_DestroyTexture(inputBox);
            TTF_CloseFont(inputFont);
        }
    }

    private:
    SDL_FRect textBoxRect;
    SDL_FRect inputRect{textBoxRect};

    SDL_Texture* inputBox;
    TTF_Font* inputFont;
    std::string inputText{" |"};

    SDL_Color textColor;

    SDL_Color normColor{ 255, 255, 255, 1 };
    SDL_Color hoverColor{ 200, 200, 200, 1 };

    bool input{false};
    bool hover{false};

    bool clicked{false};
    bool submit{false};


};
