#include "raylib.h"
#include "rlgl.h"
#include <math.h>

// Tutorial 1: Transformaciones 3D
// Muestra traslacion, rotacion y escalamiento simultaneamente en una escena 3D.
// Camara orbital: flechas = angulo/radio  |  W/S = altura

int main()
{
    InitWindow(1000, 700, "Tutorial 1 - Transformaciones 3D");
    SetTargetFPS(60);

    // Camara orbital
    Camera3D cam = { 0 };
    cam.target     = { 0.0f, 1.0f, 0.0f };
    cam.up         = { 0.0f, 1.0f, 0.0f };
    cam.fovy       = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    float camAngulo = 1.57f;
    float camRadio  = 22.0f;
    float camAltura = 10.0f;

    float t = 0.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        t += dt;

        // Control de camara
        if (IsKeyDown(KEY_LEFT))  camAngulo -= 1.5f * dt;
        if (IsKeyDown(KEY_RIGHT)) camAngulo += 1.5f * dt;
        if (IsKeyDown(KEY_UP))    camRadio = fmaxf(5.0f,  camRadio - 10.0f * dt);
        if (IsKeyDown(KEY_DOWN))  camRadio = fminf(50.0f, camRadio + 10.0f * dt);
        if (IsKeyDown(KEY_W))     camAltura += 6.0f * dt;
        if (IsKeyDown(KEY_S))     camAltura = fmaxf(1.0f, camAltura - 6.0f * dt);

        cam.position.x = cosf(camAngulo) * camRadio;
        cam.position.z = sinf(camAngulo) * camRadio;
        cam.position.y = camAltura;

        // --- TRASLACION ---
        // El cubo se traslada de un extremo al otro en el eje X
        float u = fmodf(t * 0.4f, 1.0f);
        float txPos = -6.0f + 12.0f * u;

        // --- ROTACION ---
        // El cilindro rota sobre su eje Y (angulo acumulado)
        float angRot = fmodf(t * 1.5f, 6.2832f);

        // --- ESCALAMIENTO ---
        // La esfera escala uniformemente con una funcion oscilatoria
        float escala = 0.5f + 0.4f * sinf(t * 2.0f);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cam);

        DrawGrid(20, 1.0f);

        // -- TRASLACION --
        // Trayectoria de referencia
        DrawLine3D({ -6.0f, 1.0f, -4.0f }, { 6.0f, 1.0f, -4.0f }, LIGHTGRAY);
        DrawSphere({ -6.0f, 1.0f, -4.0f }, 0.15f, GREEN);
        DrawSphere({  6.0f, 1.0f, -4.0f }, 0.15f, RED);
        // Cubo trasladado
        DrawCube({ txPos, 1.0f, -4.0f }, 1.2f, 1.2f, 1.2f, SKYBLUE);
        DrawCubeWires({ txPos, 1.0f, -4.0f }, 1.2f, 1.2f, 1.2f, DARKBLUE);

        // -- ROTACION --
        // Cilindro que rota sobre su eje Y usando rlPushMatrix/rlPopMatrix
        rlPushMatrix();
            rlTranslatef(0.0f, 0.0f, 0.0f);
            rlRotatef(angRot * RAD2DEG, 0.0f, 1.0f, 0.0f);
            DrawCylinder({ 0.0f, 0.5f, 0.0f }, 0.3f, 0.9f, 1.8f, 8, ORANGE);
            DrawCylinderWires({ 0.0f, 0.5f, 0.0f }, 0.3f, 0.9f, 1.8f, 8, MAROON);
            // Brazo indicador de la rotacion
            DrawCube({ 0.9f, 1.5f, 0.0f }, 1.6f, 0.15f, 0.15f, MAROON);
        rlPopMatrix();
        // Pivote
        DrawSphereWires({ 0.0f, 1.5f, 0.0f }, 0.12f, 6, 6, GRAY);

        // -- ESCALAMIENTO --
        // Esfera que crece y encoge (pivote en origen local)
        DrawSphere({ 0.0f, escala, 4.0f }, escala, PURPLE);
        DrawSphereWires({ 0.0f, escala, 4.0f }, escala + 0.02f, 10, 10, DARKPURPLE);
        // Punto central de referencia
        DrawSphere({ 0.0f, 0.1f, 4.0f }, 0.1f, DARKPURPLE);

        EndMode3D();

        // HUD
        DrawRectangle(8, 8, 480, 90, Fade(RAYWHITE, 0.75f));
        DrawText("Tutorial 1 - Transformaciones 3D", 14, 12, 18, DARKGRAY);
        DrawText(TextFormat("Traslacion  u = %.2f   posX = %.2f", u, txPos),     14, 36, 16, DARKBLUE);
        DrawText(TextFormat("Rotacion    angulo = %.2f rad",       angRot),       14, 56, 16, ORANGE);
        DrawText(TextFormat("Escalamiento  S = %.2f",              escala),       14, 76, 16, PURPLE);
        DrawText("Camara: <- -> angulo  |  arriba/abajo zoom  |  W/S altura", 14, 680, 15, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
