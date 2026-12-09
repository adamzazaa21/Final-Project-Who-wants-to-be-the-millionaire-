// Game idea inspired by the "Who Wants to Be a Millionaire?" show.
// Font: https://fonts.google.com/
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
