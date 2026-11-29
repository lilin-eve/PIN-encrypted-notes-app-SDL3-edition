#pragma once
#include <SDL3/SDL.h>
#include <vector>

#include "Menu.h"
#include "Button.h"
#include "HeaderText.h"

class UserVault : public Menu {
    public:
    UserVault( const std::vector<SDL_FRect>& menuRects, const std::vector<SDL_FRect>& popUpRects )
    : Menu{menuRects, popUpRects} 
    {
        setMenuColor({250, 100, 15, 255});
        setMenuButtons( menuButtons, popUpButtons, queryPopUpButtons, queryTempPopUp );
        setMenuHeaders( menuHeaders, popUpHeaders );
    }

    private:

    HeaderText titleUserVault{ {100.0f, 100.0f, 350.0f, 25.0f}, 350.0f, ":)"  };

    std::vector<HeaderText> menuHeaders{ titleUserVault };


    Button createNoteButton{ {100.0f, 100.0f, 100.0f, 50.0f}, "Create new note" };

    Button readNoteButton{ {100.0f, 175.0f, 100.0f, 50.0f}, "Read existing note" };

    Button editNoteButton{ {100.0f, 250.0f, 100.0f, 50.0f}, "Edit existing note" };

    Button userSettingsButton{ {100.0f, 325.0f, 100.0f, 50.0f}, "User settings" };

    Button backButton{ {100.0f, 400.0f, 100.0f, 50.0f}, "Go back to the main menu" };

    std::vector<Button> menuButtons{ createNoteButton, readNoteButton, editNoteButton, userSettingsButton, backButton };


    
    std::vector<std::vector<Button>> popUpButtons{};


    std::vector<std::vector<HeaderText>> popUpHeaders{};


    std::vector<bool> queryPopUpButtons{};

    std::vector<bool> queryTempPopUp{};

};
