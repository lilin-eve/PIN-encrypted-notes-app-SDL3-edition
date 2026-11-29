#pragma once
#include <cmath>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>


namespace EncryptPin {

    inline int combineDigits( const std::vector<int>& pinDigits ){

        std::string pinString{};

        for ( size_t i = 0; i < pinDigits.size(); i++ ){
            pinString += std::to_string(pinDigits[i]);
        }

        int pin{ std::stoi(pinString) };

        return pin;

    }

    inline std::vector<int> splitDigits( const int& pin ){

        std::vector<int> pinDigits{};

        for ( int x = pin; x > 0; x /= 10 ){
            pinDigits.push_back( x % 10 );
        }

        std::reverse( pinDigits.begin(), pinDigits.end() );

        return pinDigits;

    }

    inline std::vector<int> encryptPinDigits( const std::vector<int>& pinDigits ){

        std::vector<int> encryptedPinDigits{};

        for ( size_t i = 0; i < pinDigits.size(); i++ ){
            encryptedPinDigits.push_back( (pinDigits[i] + 7) % 10 );
        }
        
        return encryptedPinDigits;

    }

    inline std::vector<int> decryptPinDigits( const std::vector<int>& encryptedPinDigits ){

        std::vector<int> decryptedPinDigits{};

        for ( size_t i = 0; i < encryptedPinDigits.size(); i++ ){
            decryptedPinDigits.push_back( (encryptedPinDigits[i] + 3) % 10 );
        }

        return decryptedPinDigits;

    }

    inline int decryptPin( const int& encryptedPin ){

        std::vector<int> encryptedPinDigits{ splitDigits(encryptedPin) };

        std::vector<int> decryptedPinDigits{ decryptPinDigits(encryptedPinDigits) };

        int decryptedPin{ combineDigits(decryptedPinDigits) };

        return decryptedPin;

    }

    inline int encryptPin( const int& pin ){

        std::vector<int> pinDigits{ splitDigits(pin) };

        std::vector<int> encryptedPinDigits{ encryptPinDigits(pinDigits) };

        int encryptedPin{ combineDigits(encryptedPinDigits) };

        return encryptedPin;

    }

    inline bool checkDigits( const std::string& pinString ){

        bool confirmDigits{false};

        for ( char ch : pinString ){
            if (!std::isdigit(ch)){
                return confirmDigits;
            }
        }

        confirmDigits = true;

        return confirmDigits;

    }

}
