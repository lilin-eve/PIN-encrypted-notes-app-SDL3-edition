#pragma once
#include <SDL3/SDL.h>
#include "Menu.h"
#include <vector>
#include <iostream>

//  #include "MenuButtons.h"
#include "HeaderText.h"
#include "Button.h"
#include "MenuEvents.h"
#include "SearchUserVals.h"

class MainMenu : public Menu {
    public:
    MainMenu( const std::vector<SDL_FRect>& menuRects, const std::vector<SDL_FRect>& popUpRects )
    : Menu{menuRects, popUpRects}
    {
        //  setMenuColor({0, 255, 0, 255});
        //  setPopUpColor({});
        setMenuInput( false );
        setPopUpInput( queryPopUpInput );
        setMenuButtons( menuButtons, popUpButtons, queryPopUpButtons, queryTempPopUp );
        setMenuHeaders( menuHeaders, popUpHeaders );
    }

    virtual void onClick( const size_t& buttonNum ) override {

        //  for ( size_t i = 0; i < buttons.size(); i++ ){
            //  buttons[i].unClick();
        //  }

        using namespace MenuEvents;
        if ( !queryPopUp() ){

            if ( buttonNum == 0 ){
                flipPopUp(0);
            }
            else if ( buttonNum == 1 ){
                std::cout << "Pushing global settings event." << std::endl;
                SDL_Event globalEvent{ .type = OPEN_GLOBAL_SETTINGS };
                SDL_PushEvent(&globalEvent);
            }
            else if ( buttonNum == 2 ){
                SDL_Event appQuit{ .type = SDL_EVENT_QUIT };
                SDL_PushEvent(&appQuit);
            }
        }
        else {
            using namespace SearchUserVals;
            if ( getPopUpWindowNum() == 0 ){
                //  create new user
                if ( buttonNum == 0 ){
                    std::cout << "Proceeding to search user for new user . . . " << std::endl;
                    newUser = true;
                    SDL_Event searchEvent{ .type = OPEN_SEARCH_USER };
                    SDL_PushEvent(&searchEvent);
                }
                //  search existing user
                else if ( buttonNum == 1 ){
                    std::cout << "Proceeding to search user for existing user . . . " << std::endl;
                    newUser = false;
                    SDL_Event searchEvent{ .type = OPEN_SEARCH_USER };
                    SDL_PushEvent(&searchEvent);
                }
                else if ( buttonNum == 2 ){
                    flipPopUp(0);
                    return;
                }

                flipPopUp(0);

            }
            
        }

    }

    private:

    HeaderText menuTitle{ {75.0f, 75.0f, 450.0f, 50.0f}, 450.0f, "Welcome to PIN-encrypted notes app! :3 " };

    std::vector<HeaderText> menuHeaders{ menuTitle };


    Button promptSearchUser{ {100.0f, 100.0f, 150.0f, 50.0f}, "~Enter vault~" };

    Button globalSettings{ {100.0f, 200.0f, 150.0f, 50.0f}, "Global Settings" };

    Button appQuit{ {100.0f, 300.0f, 150.0f, 50.0f}, "Quit app" };


    HeaderText popUp0promptHeader{ {75.0f, 75.0f, 250.0f, 25.0f}, 250.0f, "bruh." };

    std::vector<std::vector<HeaderText>> popUpHeaders{ {popUp0promptHeader} };

    //  SDL_FRect popUp{75.0f, 200.0f, 400.0f, 250.0f};

    Button createUser{ {125.0f, 225.0f, 150.0f, 50.0f}, "Create new user" };
    Button searchUser{ {300.0f, 225.0f, 150.0f, 50.0f}, "Log-in to existing user" };
    Button backButton{ {200.0f, 300.0f, 150.0f, 50.0f}, "Go back" };

    std::vector<Button> menuButtons{ promptSearchUser, globalSettings, appQuit };
    std::vector<Button> popUp0promptButtons{ createUser, searchUser, backButton };
    std::vector<std::vector<Button>> popUpButtons{ popUp0promptButtons };
    std::vector<bool> queryPopUpButtons{ true };
    std::vector<bool> queryTempPopUp{ false };
    std::vector<bool> queryPopUpInput{ false };
    //  std::vector<size_t> buttonMenuIDs{ 1, 2, 9 };


};
