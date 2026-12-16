#include <raylib.h>
#include "game.h"
#include "colors.h"
#include <iostream>

double lastUpdateTime = 0;

bool EventTriggered(double interval){

    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval){
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

int main() {
    //game window
    InitWindow(500,620,"Tetris"); 
    SetTargetFPS(60);

    Game game;
    Font font = LoadFontEx("Font/monogram.ttf", 64, 0, 0);

    while (!WindowShouldClose()) {
        
        game.HandleInput();
        
        if(game.state == GameState::Playing){
            UpdateMusicStream(game.music);
        }else if (game.state == GameState::GameOver){
            StopMusicStream(game.music);
        }
        
        if(EventTriggered(0.2)){
            game.MoveBlockDown();
        }
        
        BeginDrawing(); // begin de canvas drawing
        
            ClearBackground(darkBlue);
            //Score
            DrawRectangleRounded({320,55,170,60}, 0.3, 6, lightBlue);
            
            DrawTextEx(font,"Score", {365,15},38,2, WHITE);
            
            char scoreText[10];
            
            sprintf(scoreText, "%d", game.score);
            
            Vector2 textSize = MeasureTextEx(font,scoreText,38,2);
            
            //hay q agarrar el width y se agarra con la x
            DrawTextEx(font,scoreText, {320 + (170 - textSize.x) / 2,65},38,2, WHITE);
            
            DrawTextEx(font,"Next", {370,175},38,2, WHITE);
            
            DrawRectangleRounded({320,215,170,180}, 0.3, 6, lightBlue);
            
            
            game.Draw();
            if(game.state == GameState::GameOver){
                
                DrawRectangle(0,0,500,620, Fade(BLACK, 0.75f));
                Vector2 gameOverSize = MeasureTextEx(font, "GAME OVER", 38, 2);
                DrawTextEx(font,"GAME OVER", {(500 -gameOverSize.x) / 2, (620 - gameOverSize.y) / 2},38,2, WHITE);
                
            }

            if(game.state == GameState::Paused){
                
                DrawRectangle(0,0,500,620, Fade(BLACK, 0.75f));
                Vector2 pauseSize = MeasureTextEx(font, "PAUSED", 38, 2);
                DrawTextEx(font,"PAUSED", {(500 -pauseSize.x) / 2, (620 - pauseSize.y) / 2},38,2, WHITE);
                
            }


        EndDrawing();
    
    }
    
    CloseWindow();


    
}