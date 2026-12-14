#include "Decode.h"
#include "Encode.h"
#include "GFNumber.h"
#include <iostream>
#define NUMBER_ERRORS 2

#include <string>
int main() {
    // Clear screen
    std::cout << "\033[2J" << std::flush;
    while(true) {
        std::string message;
        std::cout << "Enter a message: " << std::flush;
        // std::cin >> message;
        std::getline(std::cin, message);
        std::cout << std::endl;
        std::deque<GFNumber> bytes(message.begin(), message.end());
        // Create xvals.
        std::vector<GFNumber> xvals = std::vector<GFNumber>();
        for(int i = 0; i < message.size() + NUMBER_ERRORS * 2; i++) {
            xvals.push_back(i);
        }

        // Original
        std::cout << "Original message:" << std::endl;
        for(GFNumber i : bytes) {
            std::cout << i << " ";
        }
        std::cout << std::endl;
        for(GFNumber i : bytes) {
            std::cout << i.asChar();
        }
        std::cout << std::endl << std::endl;;

        std::cout << "Encoded form:" << std::endl;
        auto encoded = encode(Polynomial(bytes), xvals);
        // Show encoded form
        for(GFNumber i : encoded.value()) {
            std::cout << i << " ";
        }
        std::cout << std::endl;
        for(GFNumber i : encoded.value()) {
            std::cout << i.asChar();
        }
        std::cout << std::endl << std::endl;;

        // Apply errors
        std::cout << "Errors applied:" << std::endl;
        for(int i = 0; i < NUMBER_ERRORS; i++) {
            auto temp = encoded.value();
            temp[i] = i;
            encoded = Polynomial(temp);
        }
        // Show encoded form with errors
        std::cout << "\x1b[48;2;200;0;0m";
        for(int i = 0; i < encoded.value().size(); i++) {
            if(i > NUMBER_ERRORS - 1) {
                std::cout << "\033[0m";
            }
            std::cout << encoded.value()[i] << " ";
        }
        std::cout << std::endl;
        std::cout << "\x1b[48;2;200;0;0m";
        for(int i = 0; i < encoded.value().size(); i++) {
            if(i > NUMBER_ERRORS - 1) {
                std::cout << "\033[0m";
            }
            std::cout << encoded.value()[i].asChar();
        }
        std::cout << std::endl << std::endl;;

        // Decoding
        std::cout << "Decoded:" << std::endl;
        auto decoded = decode(encoded, xvals, message.size());
        for(int i = 0; i < decoded.value().size(); i++) {
            if(decoded.value()[i] == message[i]) {
                std::cout << "\x1b[48;2;0;100;0m";
            } else {
                std::cout << "\x1b[48;2;200;0;0m";
            }
            std::cout << decoded.value()[i] << " ";
        }
        std::cout << "\x1b[0m" << std::endl;
        for(int i = 0; i < decoded.value().size(); i++) {
            if(decoded.value()[i] == message[i]) {
                std::cout << "\x1b[48;2;0;100;0m";
            } else {
                std::cout << "\x1b[48;2;200;0;0m";
            }
            std::cout << decoded.value()[i].asChar();
        }
        std::cout << "\x1b[0m" << std::endl;

        std::cout << std::endl;
    }
    return 0;
}
