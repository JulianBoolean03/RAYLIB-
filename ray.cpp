
#include "raylib.h"

typedef struct {
  int size;
  float positionX;
  float positionY;
  float velocityX;
  float velocityY;
  float mass;
} Ball;

bool gravityOn = false;
const float GRAVITY = 980.0f;

void teleport_back(Ball *b, int width, int height) {
  bool hitLeft = (b->positionX - b->size) <= 0.0f;
  bool hitRight = (b->positionX + b->size) >= (float)width;
  bool hitTop = (b->positionY - b->size) <= 0.0f;
  bool hitBottom = (b->positionY + b->size) >= (float)height;

  if (hitLeft || hitRight || hitTop || hitBottom) {
    b->positionX = width / 2.0f;
    b->positionY = height / 2.0f;
  }
}

int main() {
  const int screenWidth = 800;
  const int screenHeight = 600;
  InitWindow(screenWidth, screenHeight, "Raylib + C++ + Neovim");
  SetTargetFPS(60);

  Ball b;
  Ball a;

  a.size = 50;
  a.positionY = screenHeight / 2.0f;
  a.positionX = screenWidth / 2.0f;
  a.velocityY = 0.0f;
  a.velocityX = 0.0f;
  a.mass = 10.0;

  b.size = 50;
  b.positionX = screenWidth / 2.0f;
  b.positionY = screenHeight / 2.0f;
  b.velocityX = 0.0f;
  b.velocityY = 0.0f;
  b.mass = 10.0;

  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    a.velocityX = 0.0f;
    a.velocityY = 0.0f;

    if (IsKeyDown(KEY_S))
      a.velocityY = 200.0f;
    if (IsKeyDown(KEY_W))
      a.velocityY = -200.0f;
    if (IsKeyDown(KEY_D))
      a.velocityX = 200.0f;
    if (IsKeyDown(KEY_A))
      a.velocityX = -200.0f;

    b.velocityX = 0.0f;
    b.velocityY = 0.0f;
    if (IsKeyDown(KEY_RIGHT))
      b.velocityX = 200.0f;
    if (IsKeyDown(KEY_LEFT))
      b.velocityX = -200.0f;
    if (IsKeyDown(KEY_DOWN))
      b.velocityY = 200.0f;
    if (IsKeyDown(KEY_UP))
      b.velocityY = -200.0f;

    if (IsKeyPressed(KEY_G))
      gravityOn = !gravityOn;

    if (gravityOn) {
      b.velocityY += GRAVITY * dt * b.mass;
      a.velocityY += GRAVITY * dt * a.mass;
    }

    // adding the velocity :D
    b.positionX += b.velocityX * dt;
    b.positionY += b.velocityY * dt;
    a.positionX += a.velocityX * dt;
    a.positionY += a.velocityY * dt;

    teleport_back(&b, screenWidth, screenHeight);
    teleport_back(&a, screenWidth, screenHeight);

    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawText(
        TextFormat("Ball position: (%.1f, %.1f)", b.positionX, b.positionY),
        200, 200, 24, BLACK);

    DrawText(TextFormat("[G] Gravity: %s", gravityOn ? "ON" : "OFF"), 10, 10,
             20, DARKGRAY);

    DrawCircle(b.positionX, b.positionY, (float)b.size, MAROON);
    DrawCircle(a.positionX, a.positionY, (float)a.size, BLACK);

    EndDrawing();
  }
  CloseWindow();
  return 0;
}
