
#include <iostream>
#include "EcoSystem.h"

int main() 
{
    srand(time(0));
    Ecosystem system;
    system.Init();
    std::cout << "\x1b[2J";

    while (true) {
        system.Update();
        system.Draw();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
