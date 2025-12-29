#include <vector>
#include <cmath>
#include "raylib.h"

struct Bala {
    Vector2 pos;
    Vector2 vel;
    bool activa;
};

struct DisparoEnemigo {
    Vector2 pos;
    float speed;
    bool activo;
};

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Proyecto Furia Cinetica | Version Sprites");


    enum GameState { MENU, GAME, GAMEOVER, WIN };
    GameState state = MENU;


    Vector2 playerPos = { screenWidth / 2.0f, screenHeight - 80 };
    int vidas = 3;
    int score = 0;
    int scoreObjetivo = 2500;


    Rectangle enemigoHorizontal = { 100, 50, 80, 30 };
    float velEnemigo = 3;


    std::vector<Bala> balasJugador;
    float velocidadBala = 7.0f;


    std::vector<DisparoEnemigo> disparosEnemigo;
    float timerDisparo = 0;
    float cadenciaDisparo = 1.2f;


    Texture2D imgJugador = LoadTexture("Assets/jugador.png");
    Texture2D imgEnemigo = LoadTexture("Assets/enemigo.png");
    Texture2D imgBalaJugador = LoadTexture("Assets/proyectil.png");
    Texture2D imgBalaEnemigo = LoadTexture("Assets/proyectilenemigo.png");
    Texture2D imgFondo = LoadTexture("Assets/messi-ronaldo.png");

    Rectangle srcFondo = { 0, 0, (float)imgFondo.width, (float)imgFondo.height };
    Rectangle destFondo = { 0, 0, screenWidth, screenHeight };

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        if (state == MENU) {
            if (IsKeyPressed(KEY_ENTER)) {
                vidas = 3;
                score = 0;
                disparosEnemigo.clear();
                balasJugador.clear();
                enemigoHorizontal.x = 100;
                state = GAME;
            }
        }

        if (state == GAME) {

            if (score >= scoreObjetivo) state = WIN;

            enemigoHorizontal.x += velEnemigo;
            if (enemigoHorizontal.x <= 0 || enemigoHorizontal.x + enemigoHorizontal.width >= screenWidth)
                velEnemigo *= -1;

                     timerDisparo += GetFrameTime();
            if (timerDisparo >= cadenciaDisparo) {
                timerDisparo = 0;
                DisparoEnemigo d = { {enemigoHorizontal.x + imgEnemigo.width / 2, enemigoHorizontal.y + imgEnemigo.height}, 4, true };
                disparosEnemigo.push_back(d);
            }

            for (auto& d : disparosEnemigo) {
                if (!d.activo) continue;
                d.pos.y += d.speed;
                if (d.pos.y > screenHeight) d.activo = false;

                Rectangle jugadorRect = { playerPos.x - imgJugador.width / 2, playerPos.y - imgJugador.height / 2,
                                          (float)imgJugador.width, (float)imgJugador.height };
                Rectangle balaE = { d.pos.x, d.pos.y, (float)imgBalaEnemigo.width, (float)imgBalaEnemigo.height };

                if (CheckCollisionRecs(jugadorRect, balaE)) {
                    d.activo = false;
                    vidas--;
                    if (vidas <= 0) state = GAMEOVER;
                }
            }

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 objetivo = GetMousePosition();
                Vector2 dir = { objetivo.x - playerPos.x, objetivo.y - playerPos.y };
                float mag = sqrtf(dir.x * dir.x + dir.y * dir.y);
                dir.x /= mag; dir.y /= mag;

                balasJugador.push_back({ playerPos, {dir.x * velocidadBala, dir.y * velocidadBala}, true });
            }

            for (auto& b : balasJugador) {
                if (!b.activa) continue;
                b.pos.x += b.vel.x;
                b.pos.y += b.vel.y;

                Rectangle balaRect = { b.pos.x, b.pos.y, (float)imgBalaJugador.width, (float)imgBalaJugador.height };
                Rectangle enemigoRect = { enemigoHorizontal.x, enemigoHorizontal.y, (float)imgEnemigo.width, (float)imgEnemigo.height };

                if (CheckCollisionRecs(balaRect, enemigoRect)) {
                    b.activa = false;
                    score += 250;
                }

                if (b.pos.y < 0 || b.pos.y > screenHeight || b.pos.x < 0 || b.pos.x > screenWidth)
                    b.activa = false;
            }
        }

          if (state == GAMEOVER && IsKeyPressed(KEY_ENTER)) state = MENU;
        if (state == WIN && IsKeyPressed(KEY_ENTER)) state = MENU;

        BeginDrawing();
        ClearBackground(BLACK);

        if (state == MENU) {
            DrawText("OPERACION FURIA CINETICA", 200, 200, 30, WHITE);
            DrawText("ENTER PARA COMENZAR", 250, 300, 20, RAYWHITE);
        }

        if (state == GAME) {

            DrawTexturePro(imgFondo, srcFondo, destFondo, { 0,0 }, 0.0f, WHITE);

            DrawTexture(imgJugador, playerPos.x - imgJugador.width / 2, playerPos.y - imgJugador.height / 2, WHITE);
            DrawTexture(imgEnemigo, enemigoHorizontal.x, enemigoHorizontal.y, WHITE);

            for (auto& d : disparosEnemigo) if (d.activo) DrawTexture(imgBalaEnemigo, d.pos.x, d.pos.y, WHITE);
            for (auto& b : balasJugador)    if (b.activa) DrawTexture(imgBalaJugador, b.pos.x, b.pos.y, WHITE);

            DrawText(TextFormat("VIDAS: %i", vidas), 20, 20, 20, WHITE);
            DrawText(TextFormat("SCORE: %i", score), 20, 50, 20, WHITE);
            DrawText(TextFormat("META: %i", scoreObjetivo), 20, 80, 20, GREEN);
        }

        if (state == GAMEOVER) {
            DrawText("GAME OVER", 300, 250, 40, RED);
            DrawText("ENTER PARA VOLVER", 260, 330, 20, WHITE);
        }

        if (state == WIN) {
            DrawText("VICTORIA! SUPERASTE 2500 PUNTOS!", 120, 250, 30, GREEN);
            DrawText("ENTER PARA VOLVER", 260, 330, 20, WHITE);
        }

        EndDrawing();
    }

    UnloadTexture(imgJugador);
    UnloadTexture(imgEnemigo);
    UnloadTexture(imgBalaJugador);
    UnloadTexture(imgBalaEnemigo);
    UnloadTexture(imgFondo);

    CloseWindow();
    return 0;
}
