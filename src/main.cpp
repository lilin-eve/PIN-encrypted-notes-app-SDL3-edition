#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <fstream>
#include <filesystem>
#include <iostream>

#include "WindowRenderer.h"
#include "UI.h"
#include "SystemFiles.h"
#include "MenuEvents.h"
#include "ErrorHandling.h"
#include <string>


int main (){

    if (!SDL_Init(SDL_INIT_VIDEO)){
        #ifdef ERROR_LOGGING
        checkSDLError( " initializing SDL video subsystems " );
        #endif
        return 1;
    }

    if ( !TTF_Init() ){
        #ifdef ERROR_LOGGING
        checkSDLError( " initializing SDL_ttf subsystems " );
        #endif
        return 1;
    }

    if ( !initAppFiles( getLocalPath() ) ){
        std::cout << "Error initializing & verifying system directories & files." << std::endl;
        return 1;
    }

    WindowRenderer appWindow{ 700, 500 };

    UI uiManager{ appWindow.getRenderer(), appWindow.getWindow() };

    std::vector<int> windowDimensions{ appWindow.getWidth(), appWindow.getHeight() };


    //  std::string fontPath{ getFontDirectory() };

    bool isRunning{true};
    SDL_Event event;

    SDL_StartTextInput( appWindow.getWindow() );
    while (isRunning){

        while (SDL_PollEvent( &event )){

            for ( size_t i = 0; i < MenuEvents::menuEvents.size(); i++ ){
                if ( event.type == MenuEvents::menuEvents[i] ){
                    MenuEvents::switchMenu( event );
                }
            }

            uiManager.handleEvent( event );

            if ( event.type == SDL_EVENT_QUIT ){
                std::cout << "Exiting SDL application . . . " << std::endl;
                isRunning = false;
            }
        }

        appWindow.clear();


        appWindow.render();

        uiManager.render();


        appWindow.update();

    }

    TTF_Quit();

    SDL_Quit();

    return 0;

}
