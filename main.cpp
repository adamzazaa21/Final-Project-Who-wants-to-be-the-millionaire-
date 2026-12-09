

// Game idea inspired by "Papers, Please" by Lucas Pope 
// Theme: Crawford & Joler, "Calculating Empires", https://calculatingempires.net/
// Font: https://fonts.google.com/
// Music: https://pixabay.com/music/search/detective/
// raylib functions: https://www.raylib.com/cheatsheet/raylib_cheatsheet_v5.5.pdf

#include "raylib.h"
#include <vector>
#include <string>
#include <iostream>

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "PAPERS KILL");
    SetTargetFPS(60);

    // font
    gameFont = GetFontDefault();
    bool fontLoaded = false;
    const char* fontPath = "assets/font.ttf";
    if (FileExists(fontPath)) {
        gameFont = LoadFontEx(fontPath, 64, NULL, 0);
        SetTextureFilter(gameFont.texture, TEXTURE_FILTER_BILINEAR);
        fontLoaded = true;
    }
  

}

    CloseWindow();
    return 0;
}
