#include "raylib.h"
#include <string>
#include <algorithm>

enum PokemonType { ELECTRIC, FIRE, WATER };
enum GameState { PLAYER_TURN, ENEMY_TURN, MESSAGE, WIN, LOSE };

struct Pokemon {
    std::string name;
    int hp;
    int maxHp;
    int attack;
    PokemonType type;
};

float GetDamageMultiplier(PokemonType attacker, PokemonType defender) {
    if (attacker == ELECTRIC && defender == FIRE) return 2.0f; 
    if (attacker == FIRE && defender == ELECTRIC) return 0.5f; 
    return 1.0f; 
}

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Pokemon Battle - Fixed Sizing");
    SetTargetFPS(60);

    // 1. Load Textures
    Texture2D playerTex = LoadTexture("pikachu.png");
    Texture2D enemyTex = LoadTexture("char game.png");

    // 2. NEW SCALING SETTINGS
    // Since your images are huge, let's try 0.1f (10% size)
    // If they are still too big, change these to 0.05f
    float playerScale = 0.15f; 
    float enemyScale = 0.15f;

    Pokemon player = {"Pikachu", 100, 100, 20, ELECTRIC};
    Pokemon enemy = {"Charmander", 100, 100, 15, FIRE};
    
    GameState currentState = PLAYER_TURN;
    bool lastTurnByPlayer = false; 
    std::string battleMessage = "A wild Charmander appeared! What will Pikachu do?";

    while (!WindowShouldClose()) {
        if (currentState == PLAYER_TURN) {
            if (IsKeyPressed(KEY_A)) {
                int damage = (int)(player.attack * GetDamageMultiplier(player.type, enemy.type));
                enemy.hp = std::max(0, enemy.hp - damage);
                battleMessage = player.name + " used Thunderbolt!";
                lastTurnByPlayer = true;
                currentState = MESSAGE;
            }
            else if (IsKeyPressed(KEY_H)) {
                player.hp = std::min(player.maxHp, player.hp + 30);
                battleMessage = player.name + " used a Potion!";
                lastTurnByPlayer = true; 
                currentState = MESSAGE;
            }
        } 

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // --- Draw Scaled Pokemon ---
        // Adjusted coordinates to keep them in their "corners"
        if (playerTex.id > 0) {
            DrawTextureEx(playerTex, (Vector2){100, 180}, 0.0f, playerScale, WHITE);
        }

        if (enemyTex.id > 0) {
            DrawTextureEx(enemyTex, (Vector2){500, 80}, 0.0f, enemyScale, WHITE);
        }

        // UI - Enemy Info
        DrawText(enemy.name.c_str(), 500, 40, 20, DARKGRAY);
        DrawRectangle(500, 65, 200, 15, LIGHTGRAY);
        DrawRectangle(500, 65, std::max(0, (enemy.hp * 2)), 15, RED);

        // UI - Player Info
        DrawText(player.name.c_str(), 100, 330, 20, DARKGRAY);
        DrawRectangle(100, 355, 200, 15, LIGHTGRAY);
        DrawRectangle(100, 355, std::max(0, (player.hp * 2)), 15, GREEN);
        DrawText(TextFormat("HP: %i/%i", player.hp, player.maxHp), 100, 375, 15, GRAY);

        // Dialog Box
        DrawRectangle(0, 390, 800, 60, BLACK);
        DrawText(battleMessage.c_str(), 20, 410, 20, WHITE);

        if (currentState == PLAYER_TURN) {
            DrawText("[A] Attack   [H] Heal", 550, 360, 20, DARKBLUE);
        }

        if (currentState == MESSAGE) {
            DrawText("Press [X] to continue", 630, 430, 14, GOLD);
            if (IsKeyPressed(KEY_X)) {
                if (enemy.hp <= 0) currentState = WIN;
                else if (player.hp <= 0) currentState = LOSE;
                else {
                    if (lastTurnByPlayer) {
                        int damage = (int)(enemy.attack * GetDamageMultiplier(enemy.type, player.type));
                        player.hp = std::max(0, player.hp - damage);
                        battleMessage = enemy.name + " used Ember!";
                        lastTurnByPlayer = false; 
                        currentState = MESSAGE; 
                    } else {
                        battleMessage = "What will " + player.name + " do?";
                        currentState = PLAYER_TURN;
                    }
                }
            }
        }

        if (currentState == WIN) DrawText("VICTORY!", 300, 180, 40, LIME);
        if (currentState == LOSE) DrawText("DEFEATED...", 300, 180, 40, RED);

        EndDrawing();
    }

    UnloadTexture(playerTex);
    UnloadTexture(enemyTex);
    CloseWindow();
    return 0;
}