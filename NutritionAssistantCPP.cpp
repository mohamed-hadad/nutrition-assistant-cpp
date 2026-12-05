#include <iostream>
#include "clsConsoleUI.h"
#include "clsWelcomeScreen.h"

int main()
{
	clsConsoleUI::Init(); // Sets up the console so colors and special characters work correctly.
	clsWelcomeScreen::ShowWelcomeScreen();
}
