#pragma once
#include <SDL3/SDL.h>
#include "ErrorHandling.h"

class WindowRenderer {
    public:
    WindowRenderer( const int& windowWidth, const int& windowHeight )
    : windowWidth{windowWidth},
    windowHeight{windowHeight}
    {
        //  create window
        appWindow = SDL_CreateWindow( "PIN Encrypted Notes app", getWidth(), getHeight(), 0 );
        #ifdef ERROR_LOGGING
        checkSDLError( "creating window" );
        #endif 

        //  create renderer
        appRenderer = SDL_CreateRenderer( appWindow, nullptr );
        #ifdef ERROR_LOGGING
        checkSDLError( "creating window renderer" );
        #endif
    }

    void render(){

        auto[ r, g, b, a ]{backgroundColor};

        SDL_SetRenderDrawColor( appRenderer, r, g, b, a );

        SDL_RenderFillRect( appRenderer, nullptr );

    }

    void update(){

        SDL_RenderPresent( appRenderer );

    }

    SDL_Renderer* getRenderer() const {
        return appRenderer;
    }

    SDL_Window* getWindow() const {
        return appWindow;
    }

    SDL_Color getBackgroundColor() const {
        return backgroundColor;
    }

    void handleEvent( SDL_Event& event ){

    }

    void clear(){
        SDL_RenderClear( appRenderer );
    }
    

    int getWidth() const {
        return windowWidth;
    }

    int getHeight() const {
        return windowHeight;
    }

    void setBackgroundColor( const SDL_Color& newColor ){
        backgroundColor = newColor;
    }

    SDL_Surface* getSurface() const {
        return SDL_GetWindowSurface(appWindow);
    }

    WindowRenderer(const WindowRenderer&) = delete;
    WindowRenderer& operator=(const WindowRenderer&) = delete;

    ~WindowRenderer(){
        if ( appWindow && appRenderer && SDL_WasInit(SDL_INIT_VIDEO) ){
            SDL_DestroyWindow(appWindow);
            SDL_DestroyRenderer(appRenderer);
        }
    }

    private:
    SDL_Window* appWindow{nullptr};
    SDL_Renderer* appRenderer{nullptr};


    int windowWidth{};
    int windowHeight{};

    SDL_Color backgroundColor{ 50, 50, 50, 255 };
    
};
