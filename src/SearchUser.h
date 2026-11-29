#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <tuple>
#include <utility>
#include <iostream>

#include "Menu.h"
#include "HeaderText.h"
#include "Button.h"
#include "TextBox.h"
#include "SearchUserVals.h"
#include "SystemFiles.h"

class SearchUser : public Menu {
    public:
    SearchUser( const std::vector<SDL_FRect>& menuRects, const std::vector<SDL_FRect>& popUpRects )
    : Menu{menuRects, popUpRects}
    {
        setMenuInput( true );
        setPopUpInput( queryInputPopUp );
        setMenuColor({250, 150, 0, 255});
        setMenuButtons(menuButtons, popUpButtons, queryPopUpButtons, queryTempPopUp);
        setMenuHeaders( menuHeaders, popUpHeaders );
    }

    void renderTextInput( SDL_Renderer* appRenderer ) {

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
            promptName.clear();
            SearchUserVals::gotName = true;
            std::cout << "User successfully verified, proceeding to check pin . . . " << std::endl;
            SDL_Event checkPin{ .type = OPEN_CHECK_PIN };
            SDL_PushEvent(&checkPin);
        }

    }

    virtual void onSubmit() override {

        using namespace SearchUserVals;
        promptName = userInput.getInputText();
        userInput.clearTextBox();

        std::tuple<bool, size_t, size_t> results{ searchUsersFile( promptName ) };

        currentUserTotal = std::get<2>(results);

        if ( !newUser ){
            if ( std::get<0>(results) == true ){
                currentUserNum = std::get<1>(results);
                if ( verifyUser( currentUserNum ) == true ){
                    //  pop-up for user found & verified
                    flipPopUp(0);
                }
                else {
                    //  add 'unverifiedUser'
                }
            }
            else {
                //  pop-up for user not found
                flipPopUp(1);
            }
        }
        else {
            if ( !std::get<0>(results) ){
                if ( currentUserTotal < 5 ){
                    if ( updateFileLine( "users.txt", std::get<2>(results), promptName ) == true){
                        if ( confirmTargetLine( "users.txt", std::get<2>(results), promptName ) ){
                            currentUserNum = std::get<2>(results);
                            if ( verifyUser( currentUserNum ) == true ){
                                //  pop-up for success add user & user verified
                                flipPopUp(2);
                            }
                            else {
                                //  add 'unverifiedUser'
                            }
                        }
                    }
                    else {
                        //  add 'errorAddUser'
                    }
                }
                else {
                    //  add 'errorMaxUsers'
                }
            }
            else {
                //  pop-Up for taken userName
                flipPopUp(3);
            }
        }

    }

    virtual void onClick( const size_t& buttonNum ) override {

        using namespace MenuEvents;
        if ( !queryPopUp() ){
            if ( buttonNum == 0 ){
                userInput.clearTextBox();
                std::cout << "Going back to main menu. Pushing main menu event . . ." << std::endl;
                SDL_Event mainEvent{ .type = OPEN_MAIN_MENU };
                SDL_PushEvent(&mainEvent);
            }
            else if ( buttonNum == 1 && !userInput.getInputText().empty() ) {
                onSubmit();
            }
        }
        else{
            //  pop-up for when user is not found in users.txt
            if ( getPopUpWindowNum() == 1 ){
                if ( buttonNum == 0 ){
                    flipPopUp(0);
                    SDL_Event mainEvent{ .type = OPEN_MAIN_MENU };
                    SDL_PushEvent(&mainEvent);                    
                }
                else if ( buttonNum == 1 ){
                    flipPopUp(0);
                    promptName.clear();
                }
            }
            //  pop-up for when username is taken
            else if ( getPopUpWindowNum() == 3 ){
                if ( buttonNum == 0 ){
                    flipPopUp(0);
                    SDL_Event mainEvent{ .type = OPEN_MAIN_MENU };
                    SDL_PushEvent(&mainEvent);                    
                }
                else if ( buttonNum == 1 ){
                    flipPopUp(0);
                    promptName.clear();
                }
            }

        }
        
    }

    private:
    //  bool foundUser{false};

    std::string promptName{};


    TextBox userInput{ {100.0f, 250.0f, 350.0f, 50.0f} };


    HeaderText titleSearchUser{ {100.0f, 100.0f, 350.0f, 25.0f}, 350.0f, "Enter user-name:" };

    std::vector<HeaderText> menuHeaders{ titleSearchUser };


    Button backButton{ {100.0f, 350.0f, 150.0f, 50.0f}, "Go back" };

    Button submitButton{ {300.0f, 350.0f, 150.0f, 50.0f}, "Submit" };

    std::vector<Button> menuButtons{ backButton, submitButton };


    HeaderText foundUserHeader{ {75.0f, 75.0f, 250.0f, 25.0f}, 250.0f, "User found." };

    HeaderText notFoundUserHeader{ {75.0f, 75.0f, 250.0f, 25.0f}, 250.0f, "User not found.\n Would you like to create user, search another username, or go back to the main menu?" };

    HeaderText successAddUserHeader{ {75.0f, 75.0f, 250.0f, 25.0f}, 250.0f, "User added successfully." };

    //  HeaderText failAddUserNameHeader{ {125.0f, 210.0f, 250.0f, 25.0f}, 250.0f, "User added successfully.\n Welcome to your personal notes vault, " + userName + "! :)" };

    HeaderText takenUserNameHeader{ {75.0f, 75.0f, 250.0f, 25.0f}, 250.0f, "Username is taken.\n Would you like to choose a different username or go back to the main menu?" };

    std::vector<std::vector<HeaderText>> popUpHeaders{ {foundUserHeader}, {notFoundUserHeader}, {successAddUserHeader}, {takenUserNameHeader} };


    Button back0Button{ {125.0f, 225.0f, 150.0f, 50.0f}, "Go back to main menu" };

    Button createUserButton{ {200.0f, 300.0f, 150.0f, 50.0f}, "Create user with existing name" };

    Button searchUserButton{ {300.0f, 225.0f, 150.0f, 50.0f}, "Search another username" };

    std::vector<Button> notFoundUserButtons{ back0Button, searchUserButton, createUserButton };

    std::vector<Button> takenUserNameButtons{ back0Button, searchUserButton };

    std::vector<std::vector<Button>> popUpButtons{ {}, notFoundUserButtons, {}, takenUserNameButtons };


    std::vector<bool> queryPopUpButtons{ false, true, false, true };
    std::vector<bool> queryTempPopUp{ true, false, true, false };
    std::vector<bool> queryInputPopUp{ false, false, false, false };

};
