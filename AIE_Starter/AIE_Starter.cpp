/*******************************************************************************************
*
*   raylib [core] example - Basic window
*
*   Welcome to raylib!
*
*   To test examples, just press F6 and execute raylib_compile_execute script
*   Note that compiled executable is placed in the same folder as .c file
*
*   You can find all basic examples on C:\raylib\raylib\examples folder or
*   raylib official webpage: www.raylib.com
*
*   Enjoy using raylib. :)
*
*   This example has been created using raylib 1.0 (www.raylib.com)
*   raylib is licensed under an unmodified zlib/libpng license (View raylib.h for details)
*
*   Copyright (c) 2014 Ramon Santamaria (@raysan5)
*
********************************************************************************************/

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#define RAYGUI_SUPPORT_ICONS
#include "raygui.h"
#include "Pathfinding.h"
#include "NodeMap.h"
#include "Agent.h"
#include "GotoPointBehaviour.h"
#include "WanderBehaviour.h"
#include "FollowBehaviour.h"
#include "SelectorBehaviour.h"
#include "UtilityAI.h"
#include "FreeMoveBehaviour.h"
#include <string>

using namespace AIForGames;

int main(int argc, char* argv[])
{
    // Initialization
    //--------------------------------------------------------------------------------------
    int screenWidth = 800;
    int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Create map layout
    std::vector<std::string> asciiMap;
    asciiMap.push_back("00000000000000000000");
    asciiMap.push_back("01011101110011111110");
    asciiMap.push_back("01010111011010000010");
    asciiMap.push_back("01110000001111101110");
    asciiMap.push_back("01011111111000111010");
    asciiMap.push_back("01000000100011100010");
    asciiMap.push_back("01111111111110111110");
    asciiMap.push_back("00000000000000000000");

    // Create map
    NodeMap map;
    map.Initialise(asciiMap, 32);

    // Create player
    Agent agent(&map, new GotoPointBehaviour());
    //Agent agent(&map, new FreeMoveBehaviour(SWITCH));
    agent.SetNode(map.GetNode(1, 1));
    agent.SetSpeed(64);
    agent.SetColour(SKYBLUE); 
    agent.SetPathColour(WHITE);
    
    // Create enemy
    Agent enemy(&map, new UtilityAI( { new FollowBehaviour(), new WanderBehaviour() } ));
    enemy.SetNode(map.GetNode(10,6));
    enemy.SetTarget(&agent);
    enemy.SetSpeed(32);
    enemy.SetColour({ 255, 255, 0, 255 });

    float time = (float)GetTime();
    float deltaTime;

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        float fTime = (float)GetTime();
        deltaTime = fTime - time;
        time = fTime;
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

        ClearBackground(BLACK);

        // Draw map and AI path
        map.Draw();
        NodeMap::DrawPath(agent.GetPath(), agent.pathColour);
        NodeMap::DrawPath(enemy.GetPath(), enemy.pathColour);

        // update player/enemy
        agent.Update(deltaTime);
        enemy.Update(deltaTime);

        // update/draw collectables
        for (std::vector<Collectable>::iterator itr = map.GetCollectables().begin(); itr != map.GetCollectables().end(); itr++) {
            if (itr->GetPosition().x >= agent.GetPosition().x - 3 && itr->GetPosition().x <= agent.GetPosition().x + 3 &&
                itr->GetPosition().y >= agent.GetPosition().y - 3 && itr->GetPosition().y <= agent.GetPosition().y + 3)
            {
                itr = map.GetCollectables().erase(itr);
                if (itr == map.GetCollectables().end()) 
                    break;
            }
            else itr->Draw();
        }

        // draw agents
        agent.Draw();
        enemy.Draw();

        // Display text if the player wins or is caught by the enemy
        static bool gameOver = false;
        if (enemy.GetPosition().x >= agent.GetPosition().x - 4 && enemy.GetPosition().x <= agent.GetPosition().x + 4 &&
            enemy.GetPosition().y >= agent.GetPosition().y - 4 && enemy.GetPosition().y <= agent.GetPosition().y + 4 && 
            !map.GetCollectables().empty()) {
            gameOver = true;
        }

        if (map.GetCollectables().empty() && !gameOver) {
            DrawText("YOU WIN!", 0, 350, 22, GREEN);
        }

        if(gameOver)
            DrawText("YOU WERE CAUGHT!", 0, 350, 22, RED);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------   
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}