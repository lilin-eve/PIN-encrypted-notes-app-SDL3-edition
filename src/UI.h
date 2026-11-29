#pragma once
#include <SDL3/SDL.h>
#include "MenuEvents.h"
//  #include "MenuButtons.h"
//  #include "Button.h"

#include "MainMenu.h"
//  #include "Menu.h"
#include "SearchUser.h"
#include "CheckPin.h"
#include "UserVault.h"


class UI {
    public:
    UI( SDL_Renderer* appRenderer, SDL_Window* appWindow )
    : appRenderer{appRenderer},
    appWindow{appWindow}{}

    void render(){

        using namespace MenuEvents;
        //  menuFlip[0] is MainMenu
        if ( menuFlip[0] == true ){
            mainMenu.render( appRenderer );
        }
        //  menuFlip[1] is SearchUser
        else if ( menuFlip[1] == true ){
            searchUser.render( appRenderer );
            searchUser.renderTextInput( appRenderer );
        }
        //  menuFlip[2] is CheckPin
        else if ( menuFlip[2] == true ){
            checkPin.render( appRenderer );
            checkPin.renderTextInput( appRenderer );
        }
        //  menuFlip[3] is UserVault
        else if ( menuFlip[3] == true ){
            userVault.render( appRenderer );
        }

    }

    void handleEvent( const SDL_Event& event ){

        using namespace MenuEvents;
        //  main menu
        if ( menuFlip[0] == true ){
            mainMenu.handleEvent( event );
        }
        //  search user
        else if ( menuFlip[1] == true ){
            searchUser.handleEvent( event );
            searchUser.handleTextInput( event, appWindow );
        }
        //  check pin
        else if ( menuFlip[2] == true ){
            checkPin.handleEvent( event );
            checkPin.handleTextInput( event, appWindow );
        }
        //  user vault
        else if ( menuFlip[3] == true ){
            userVault.handleEvent( event );
        }

    }


    private:
    SDL_Renderer* appRenderer;

    SDL_Window* appWindow;

    MainMenu mainMenu{ {{50.0f, 50.0f, 500.0f, 400.0f}}, {{75.0f, 200.0f, 450.0f, 200.0f}} };

    SearchUser searchUser{ {{50.0f, 50.0f, 500.0f, 400.0f}}, {{75.0f, 200.0f, 450.0f, 200.0f}, {75.0f, 200.0f, 450.0f, 200.0f}, {75.0f, 200.0f, 450.0f, 200.0f}, {75.0f, 200.0f, 450.0f, 200.0f}} };

    CheckPin checkPin{ {{50.0f, 50.0f, 500.0f, 400.0f}}, {{75.0f, 200.0f, 450.0f, 200.0f}, {75.0f, 200.0f, 450.0f, 200.0f}, {75.0f, 200.0f, 450.0f, 200.0f}, {75.0f, 200.0f, 450.0f, 200.0f}} };

    UserVault userVault{ {{50.0f, 50.0f, 500.0f, 400.0f}}, {{75.0f, 200.0f, 450.0f, 200.0f}, {75.0f, 200.0f, 450.0f, 200.0f}, {75.0f, 200.0f, 450.0f, 200.0f}, {75.0f, 200.0f, 450.0f, 200.0f}} };



};
