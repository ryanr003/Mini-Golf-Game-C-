#include "MiniGolf.h"

int main() {
    std::cout << "===================================" << std::endl;
    std::cout << "         MINI GOLF" << std::endl;
    std::cout << "===================================" << std::endl;
    std::cout << "Welcome to Mini Golf!" << std::endl;
    std::cout << "Complete all courses with the lowest possible score!" << std::endl;
    std::cout << "Press Enter to start the game or 'q' to quit..." << std::endl;
    
    char start;
    start = std::cin.get();
    if (start == 'q' || start == 'Q') {
        return 0;
    }
    
    MiniGolf game;
    game.run();
    
    return 0;
}