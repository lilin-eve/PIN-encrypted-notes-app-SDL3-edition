#pragma once
#include <SDL3/SDL.h>
#include "Button.h"
#include "HeaderText.h"
#include <vector>
#include <tuple>
#include "MenuEvents.h"
#include "SystemFiles.h"
#include "SearchUserVals.h"

class Menu {
    public:
    Menu( const std::vector<SDL_FRect>& menuRects, const std::vector<SDL_FRect>& popUpRects )
    : menuRects{menuRects},
    menuPopUpRects{popUpRects} {}

    virtual ~Menu() = default;
    
    virtual void render( SDL_Renderer* appRenderer ){

        auto[ r, g, b, a ]{menuColor};

        SDL_SetRenderDrawColor( appRenderer, r, g, b, a );

        for ( size_t i = 0; i < menuRects.size(); i++ ){
            SDL_RenderFillRect( appRenderer, &menuRects[i] );
        }
        
        if ( !displayPopUp ){
            for ( size_t i = 0; i < menuButtons.size(); i++ ){
                menuButtons[i].render( appRenderer );
            }

            for ( size_t i = 0; i < menuHeader.size(); i++ ){
                menuHeader[i].render( appRenderer );
            }
        }
        else {
            //  std::cout << "pop up rendering . . ." << std::endl;

            auto[ r1, g1, b1, a1 ]{popUpColor};

            SDL_SetRenderDrawColor( appRenderer, r1, g1, b1, a1 );

            SDL_RenderFillRect( appRenderer, &menuPopUpRects[popUpWindowNum] );

            using namespace MenuEvents;
            if ( queryTempPopUp[popUpWindowNum] == true ) menuPause();

            if ( queryPopUpButtons[popUpWindowNum] == true ){
                for ( size_t i = 0; i < popUpButtons[popUpWindowNum].size(); i++ ){
                    popUpButtons[popUpWindowNum][i].render( appRenderer );
                }
            }

            for ( size_t i = 0; i < popUpHeader[popUpWindowNum].size(); i++ ){
                popUpHeader[popUpWindowNum][i].render( appRenderer );
            }
        }
    
    }

    virtual void onClick( const size_t& buttonNum ) {}

    virtual void onEndPause( const size_t& popUpNum ) {}
 
    virtual void onSubmit() {}

    void handleEvent( const SDL_Event& event ){


        if ( !displayPopUp ){
            //  handle keyboard input for buttons
            if ( event.type == SDL_EVENT_KEY_DOWN ){
                if ( event.key.key == SDLK_DOWN || event.key.key == SDLK_RIGHT || event.key.key == SDLK_TAB ){

                    if ( !menuInput ){
                        if ( selectedButtonNum < menuButtons.size() - 1 ){

                            selectedButtonNum++;

                        }
                        else {
                            selectedButtonNum = 0;
                        }
                    }
                    else {
                        if ( selectedButtonNum < menuButtons.size() ){

                            selectedButtonNum++;

                        }
                        else {
                            selectedButtonNum = 0;
                        }
                    }
                    
                    setCursorHover();
                    
                }
                else if ( event.key.key == SDLK_UP || event.key.key == SDLK_LEFT ){

                    if ( !menuInput ){

                        if ( selectedButtonNum > 0 ){

                            selectedButtonNum--;

                        }
                        else {
                            selectedButtonNum = menuButtons.size() - 1;
                        }

                    }
                    else {

                        if ( selectedButtonNum > 0 ){

                            selectedButtonNum--;
                        }
                        else {
                            selectedButtonNum = menuButtons.size();
                        }

                    }
                    

                    setCursorHover();
                    
                }
            }
            //  handle mouse movement for button selection
            else if ( event.type == SDL_EVENT_MOUSE_MOTION ){

                for ( size_t i = 0; i < menuButtons.size(); i++ ){
                    menuButtons[i].setHover( menuButtons[i].isOverRect( event.motion.x, event.motion.y ) );
                    if ( menuButtons[i].queryHovering() == true ) {
                        selectedButtonNum = i;
                    }
                }

            }
            else if ( event.type == SDL_EVENT_WINDOW_MOUSE_LEAVE ){
                for ( size_t i = 0; i < menuButtons.size(); i++ ){
                    menuButtons[i].setHover(false);
                }
            }


            if ( menuButtons[selectedButtonNum].queryHovering() == true ){
                if ( event.type == SDL_EVENT_KEY_DOWN ){
                    if ( event.key.key == SDLK_RETURN ) {
                        onClick( selectedButtonNum );
                    }
                }
                else if ( event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ){
                    if ( event.button.button == SDL_BUTTON_LEFT ){
                        onClick( selectedButtonNum );
                    } 
                }
            }
            else if ( menuInput == true && selectedButtonNum == getMenuButtonCount() ){
                if ( event.type == SDL_EVENT_KEY_DOWN ){
                    if ( event.key.key == SDLK_RETURN ){
                        onSubmit();
                    }
                }
            }

        }
        else {

            if ( queryPopUpButtons[popUpWindowNum] == true ){
                if ( event.type == SDL_EVENT_KEY_DOWN ){
                    if ( event.key.key == SDLK_DOWN || event.key.key == SDLK_RIGHT || event.key.key == SDLK_TAB ){

                        if ( !queryPopUpInput[popUpWindowNum] ){
                            if ( selectedButtonNum < popUpButtons[popUpWindowNum].size() - 1 ){
                                selectedButtonNum++;
                            }
                            else{
                                selectedButtonNum = 0;
                            }
                        }
                        else {
                            if ( selectedButtonNum < popUpButtons[popUpWindowNum].size() ){
                                selectedButtonNum++;
                            }
                            else{
                                selectedButtonNum = 0;
                            }
                        }

                        setCursorHover();

                    }
                    else if ( event.key.key == SDLK_UP || event.key.key == SDLK_LEFT ){

                        if ( !queryPopUpInput[popUpWindowNum] ){
                            if ( selectedButtonNum > 0 ){
                                selectedButtonNum--;
                            }
                            else {
                                selectedButtonNum = popUpButtons[popUpWindowNum].size() - 1;
                            }
                        }
                        else {
                            if ( selectedButtonNum > 0 ){
                                selectedButtonNum--;
                            }
                            else {
                                selectedButtonNum = popUpButtons[popUpWindowNum].size() - 1;
                            }
                        }

                        setCursorHover();

                    }
                }
                else if ( event.type == SDL_EVENT_MOUSE_MOTION ){
                    for ( size_t i = 0; i < popUpButtons[popUpWindowNum].size(); i++ ){
                        popUpButtons[popUpWindowNum][i].setHover( popUpButtons[popUpWindowNum][i].isOverRect( event.motion.x, event.motion.y ) );
                        if ( popUpButtons[popUpWindowNum][i].queryHovering() == true ){
                            selectedButtonNum = i;
                        }
                    }
                }
                else if ( event.type == SDL_EVENT_WINDOW_MOUSE_LEAVE ){
                    for ( size_t i = 0; i < popUpButtons[popUpWindowNum].size(); i++ ){
                        popUpButtons[popUpWindowNum][i].setHover(false);
                    }
                }

                if ( popUpButtons[popUpWindowNum][selectedButtonNum].queryHovering() == true ){
                    if ( event.type == SDL_EVENT_KEY_DOWN ){
                        if ( event.key.key == SDLK_RETURN ) onClick(selectedButtonNum);
                    }
                    else if ( event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ){
                        if ( event.button.button == SDL_BUTTON_LEFT ) onClick(selectedButtonNum);
                    }
                }

            }
            
            if ( event.type == MenuEvents::menuEvents[6] ){
                onEndPause(popUpWindowNum);
                return;
            }

        }

    }

    bool queryMenuInput() const {
        return menuInput;
    }

    void setMenuInput( const bool& update ) {
        menuInput = update;
    }

    void setPopUpInput( const std::vector<bool> inputPopUps ){
        queryPopUpInput = inputPopUps;
    }

    size_t getPopUpWindowNum() const {
        return popUpWindowNum;
    }

    size_t getPopUpButtonCount() const {
        return popUpButtons[popUpWindowNum].size();
    }

    size_t getMenuButtonCount() const {
        return menuButtons.size();
    }

    size_t getSelectedButtonNum() const {
        return selectedButtonNum;
    }

    void setSelectedButtonNum( const size_t& buttonNum ) {
        selectedButtonNum = buttonNum;
    }

    void setHeaderMessage( const bool& isPopUp, const size_t& popUpNum, const size_t& headerNum, const std::string& newMessage ){

        if ( !isPopUp ){
            menuHeader[headerNum].setHeaderText( newMessage );
        }
        else{
            popUpHeader[popUpNum][headerNum].setHeaderText( newMessage );
        }

    }

    void setMenuHeaders( const std::vector<HeaderText>& headersMenu, const std::vector<std::vector<HeaderText>>& headersPopUp ){

        menuHeader = headersMenu;

        popUpHeader = headersPopUp;

    }

    void setMenuButtons( const std::vector<Button>& buttonsMenu, const std::vector<std::vector<Button>>& buttonsPopUps, const std::vector<bool>& queryButtons, const std::vector<bool>& queryTemp ){

        menuButtons = buttonsMenu;

        popUpButtons = buttonsPopUps;

        queryPopUpButtons = queryButtons;

        queryTempPopUp = queryTemp;

        if ( !menuInput ) selectedButtonNum = buttonsMenu.size() - 1;
        else selectedButtonNum = buttonsMenu.size();

    }

    void setPopUpColor( const SDL_Color& newColor ){

        popUpColor = newColor;

    }

    void setMenuColor( const SDL_Color& newColor ){

        menuColor = newColor;

    }

    void setCursorHover(){

        if ( !displayPopUp ){
            for ( size_t i = 0; i < menuButtons.size(); i++ ){
                if ( i == selectedButtonNum ) menuButtons[i].setHover(true);
                else menuButtons[i].setHover(false);
            }
        }
        else {
            for ( size_t i = 0; i < popUpButtons[popUpWindowNum].size(); i++ ){
                if ( i == selectedButtonNum ) popUpButtons[popUpWindowNum][i].setHover(true);
                else popUpButtons[popUpWindowNum][i].setHover(false);
            }
        }

    }

    bool queryPopUp() const {
        return displayPopUp;
    }

    void flipPopUp( const size_t& popUpNum ){

        displayPopUp = !displayPopUp;

        if ( !displayPopUp ) {

            for ( size_t i = 0; i < popUpButtons[popUpWindowNum].size(); i++ ){
                popUpButtons[popUpWindowNum][i].setHover(false);
            }

            popUpWindowNum = 0;

            if (!menuInput) selectedButtonNum = menuButtons.size() - 1;
            else selectedButtonNum = menuButtons.size();

        }
        else {

            popUpWindowNum = popUpNum;

            for ( size_t i = 0; i < menuButtons.size(); i++ ){
                menuButtons[i].setHover(false);
            }

            if ( !queryPopUpInput[popUpWindowNum] ) selectedButtonNum = popUpButtons[popUpWindowNum].size() - 1;
            else selectedButtonNum = popUpButtons[popUpWindowNum].size();

        }

    }

    void clearCurrentUser() {

        using namespace SearchUserVals;
        currentUserNum = 0;
        currentUser.clear();

    }

    bool verifyUser( const size_t& userNum ) {

        bool userVerified{false};

        using namespace SearchUserVals;

        verifyUserTotal = getUserCount();

        if ( currentUserTotal == verifyUserTotal ){
            auto[gotLine, line]{getFileLine( "users.txt", userNum ) };
            if ( gotLine == true ){
                currentUser = line;
            }
            else {
                std::cout << "Error grabbing username from '/sys/users.txt'." << std::endl;
                SDL_Event appQuit{ .type = SDL_EVENT_QUIT };
                SDL_PushEvent(&appQuit);
            }
        }

        return userVerified;

    }


    private:
    std::vector<SDL_FRect> menuRects{};
    //  SDL_FRect popUp;

    std::vector<SDL_FRect> menuPopUpRects{};

    size_t popUpWindowNum{};
    bool displayPopUp{false};

    bool menuInput{false};

    std::vector<HeaderText> menuHeader{};
    std::vector<std::vector<HeaderText>> popUpHeader{};
    //  std::vector<bool> popUpPauseBools{};

    std::vector<Button> menuButtons{};
    std::vector<std::vector<Button>> popUpButtons{};
    std::vector<bool> queryPopUpButtons{};
    std::vector<bool> queryTempPopUp{};
    std::vector<bool> queryPopUpInput{};
    //  std::vector<Button> popUpButtons;

    //  default value set to last element num in menuButtons
    size_t selectedButtonNum{};

    SDL_Color menuColor{ 150, 0, 235, 255 };
    SDL_Color popUpColor{ 0, 255, 150, 255 };

};
