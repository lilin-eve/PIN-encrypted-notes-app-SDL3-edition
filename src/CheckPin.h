#pragma once
#include <SDL3/SDL.h>
#include <iostream>
#include <vector>
#include <string>

#include "SearchUserVals.h"
#include "EncryptPin.h"
#include "Menu.h"
#include "HeaderText.h"
#include "TextBox.h"
#include "Button.h"
#include "SystemFiles.h"

class CheckPin : public Menu {
    public:
    CheckPin( const std::vector<SDL_FRect>& menuRects, const std::vector<SDL_FRect>& popUpRects )
    : Menu{menuRects, popUpRects} 
    {
        setMenuInput( true );
        setPopUpInput( queryPopUpInput );
        setMenuColor({250, 15, 200, 255});
        setMenuButtons( menuButtons, popUpButtons, queryPopUpButtons, queryTempPopUp );
        setMenuHeaders( menuHeaders, popUpHeaders );
    }

    void renderTextInput( SDL_Renderer* appRenderer ){

        if ( !queryPopUp() ) userInput.render( appRenderer );

    }

    void handleTextInput( const SDL_Event& event, SDL_Window* appWindow ){

        if ( !queryPopUp() ){

            if ( getSelectedButtonNum() == getMenuButtonCount() ) userInput.startTextInput(appWindow);
            else userInput.endTextInput(appWindow);

            userInput.handleEvent( event, appWindow );

        }
        else userInput.endTextInput(appWindow);

        if ( userInput.queryClicked() == true ) {
            setSelectedButtonNum( getMenuButtonCount() );
            userInput.unClick();
        }

        if ( userInput.querySubmit() == true ){
            onSubmit();
            userInput.unClick();
        }

    }

    virtual void onEndPause( const size_t& popUpNum ) override {

        using namespace MenuEvents;
        if ( popUpNum == 0 || popUpNum == 2){
            flipPopUp(0);
            userPin.clear();
            std::cout << "User PIN successfully verified, proceeding to user vault . . . " << std::endl;
            SDL_Event openVault{ .type = OPEN_USER_VAULT };
            SDL_PushEvent(&openVault);
        }

    }

    virtual void onSubmit() override {

        userPin = userInput.getInputText();
        userInput.clearTextBox();

        using namespace EncryptPin;
        using namespace SearchUserVals;
        if ( checkDigits(userPin) == true ){
            if ( userPin.length() == 4 ){
                std::string encryptPinString{ std::to_string( encryptPin( std::stoi(userPin) ) ) };
                if ( !newUser ){
                    if ( updateFileLine( "user-pins.txt", currentUserNum, encryptPinString ) == true ){
                        if ( confirmTargetLine( "user-pins.txt", currentUserNum, encryptPinString ) == true ){
                            setHeaderMessage( true, 0, 1, "Welcome to your personal notes vault, " + currentUser + ". :)" );
                            flipPopUp(0);
                        }
                        else flipPopUp(1);
                    }
                    else flipPopUp(1);
                }
                else {
                    if ( confirmTargetLine( "user-pins.txt", currentUserNum, encryptPinString ) == true ){
                        setHeaderMessage( true, 2, 1, "Welcome to your personal notes vault, " + currentUser + ". :)" );
                        flipPopUp(2);
                    }
                    else flipPopUp(3);
                }
            }
            else {
                //  flipPopUp();
            }
        }
        else {
            //  flipPopUp();
        }

    }

    virtual void onClick( const size_t& buttonNum ) override {

        using namespace MenuEvents;
        if ( !queryPopUp() ){
            if ( buttonNum == 0 ){
                SDL_Event mainEvent{ .type = OPEN_MAIN_MENU };
                SDL_PushEvent(&mainEvent);
            }
            else if ( buttonNum == 1 ) onSubmit();
        }
        else {
            if ( getPopUpWindowNum() == 1 ){
                if ( buttonNum == 0 ){
                    clearCurrentUser();
                    SDL_Event mainEvent{ .type = OPEN_MAIN_MENU };
                    SDL_PushEvent(&mainEvent);                
                }
                else if ( buttonNum == 1 ){
                    flipPopUp(0);
                    userPin.clear();
                }
            }
            else if ( getPopUpWindowNum() == 3 ){
                if ( buttonNum == 0 ){
                    clearCurrentUser();
                    SDL_Event mainEvent{ .type = OPEN_MAIN_MENU };
                    SDL_PushEvent(&mainEvent);
                }
                else if ( buttonNum == 1 ){
                    flipPopUp(0);
                    userPin.clear();
                }
            }
        }

    }

    void setWelcomeMessage() {

        

    }

    private:
    //  std::string userName;

    std::string userPin;


    TextBox userInput{ {100.0f, 250.0f, 350.0f, 50.0f} };


    HeaderText titleCheckPin{ {100.0f, 100.0f, 350.0f, 25.0f}, 350.0f, "Enter PIN:" };

    std::vector<HeaderText> menuHeaders{ titleCheckPin };


    Button backButton{ {100.0f, 350.0f, 150.0f, 50.0f}, "Go back to main menu" };

    Button submitButton{ {300.0f, 350.0f, 150.0f, 50.0f}, "Submit" };

    std::vector<Button> menuButtons{ backButton, submitButton };

    HeaderText welcomeUser{ {125.0f, 210.0f, 250.0f, 25.0f}, 250.0f, ":)" };

    HeaderText verifiedPinHeader{ {125.0f, 100.0f, 250.0f, 25.0f}, 250.0f, "PIN verified.\n" };

    HeaderText unverifiedPinHeader{ {125.0f, 210.0f, 250.0f, 25.0f}, 250.0f, "Incorrect PIN was input 3 times.\n Would you like to try again or go back to the main menu?" };

    HeaderText successAddPinHeader{ {125.0f, 100.0f, 250.0f, 25.0f}, 250.0f, "PIN successfully set.\n" };

    HeaderText failAddPinHeader{ {125.0f, 210.0f, 250.0f, 25.0f}, 250.0f, "Error encountered when attempting to set PIN for user.\n Would you like to try again or go back to the main menu?" };

    std::vector<std::vector<HeaderText>> popUpHeaders{ {verifiedPinHeader, welcomeUser}, {unverifiedPinHeader}, {successAddPinHeader, welcomeUser}, {failAddPinHeader} };


    Button back0Button{ {125.0f, 225.0f, 150.0f, 50.0f}, "Go back to main menu" };

    Button retryButton{ {300.0f, 225.0f, 150.0f, 50.0f}, "Try again" };

    std::vector<Button> unverifiedPinButtons{ back0Button, retryButton };

    std::vector<Button> failAddPinButtons{ back0Button, retryButton };

    std::vector<std::vector<Button>> popUpButtons{ {}, unverifiedPinButtons, {}, failAddPinButtons };


    std::vector<bool> queryTempPopUp{ true, false, true, false };

    std::vector<bool> queryPopUpButtons{ false, true, false, true };

    std::vector<bool> queryPopUpInput{ false, false, false, false };


};
