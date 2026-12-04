#include "raylib.h"
#include <math.h>

// Tutorial 2: Cinematica 3D
// Muestra movimiento lineal (easing), oscilatorio y orbital simultaneamente.
// Camara orbital: flechas = angulo/radio  |  W/S = altura

int main()
{
    InitWindow(1000, 700, "Tutorial 2 - Cinematica 3D");
    SetTargetFPS(60);

    // Camara orbital
    Camera3D cam = { 0 };
    cam.target     = { 0.0f, 1.0f, 0.0f };
    cam.up         = { 0.0f, 1.0f, 0.0f };
    cam.fovy       = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    float camAngulo = 1.57f;
    float camRadio  = 24.0f;
    float camAltura = 10.0f;

    // Parametros oscilatorio
    float amplitud   = 4.0f;
    float frecuencia = 2.0f;
    float periodo    = 6.2832f / frecuencia;

    // Parametros orbital
    float radio        = 3.5f;
    float velocidadAng = 2.0f;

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

        // --- LINEAL con fmodf + easing smooth-step ---
        float u    = fmodf(t * 0.4f, 1.0f);
        float ease = u * u * (3.0f - 2.0f * u);
        Vector3 inicioL = { -8.0f, 1.0f, -4.0f };
        Vector3 finL    = {  8.0f, 1.0f, -4.0f };
        Vector3 posL = {
            inicioL.x + (finL.x - inicioL.x) * ease,
            inicioL.y,
            inicioL.z
        };

        // --- OSCILATORIO con fmodf ---
        float tCiclo = fmodf(t, periodo);
        float posOscX = amplitud * sinf(frecuencia * tCiclo);

        // --- ORBITAL con fmodf ---
        float angOrb = fmodf(velocidadAng * t, 6.2832f);
        float posOrbX = radio * cosf(angOrb);
        float posOrbZ = radio * sinf(angOrb);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cam);

        DrawGrid(22, 1.0f);

        // -- LINEAL --
        DrawLine3D(inicioL, finL, LIGHTGRAY);
        DrawSphere(inicioL, 0.18f, GREEN);
        DrawSphere(finL,    0.18f, RED);
        DrawCube(posL, 1.2f, 1.2f, 1.2f, SKYBLUE);
        DrawCubeWires(posL, 1.2f, 1.2f, 1.2f, DARKBLUE);

        // -- OSCILATORIO --
        DrawLine3D({ -amplitud, 1.0f, 0.0f }, { amplitud, 1.0f, 0.0f }, LIGHTGRAY);
        DrawSphere({ -amplitud, 1.0f, 0.0f }, 0.15f, RED);
        DrawSphere({  amplitud, 1.0f, 0.0f }, 0.15f, RED);
        DrawCylinder({ posOscX, 0.5f, 0.0f }, 0.3f, 0.6f, 1.5f, 8, PURPLE);
        DrawCylinderWires({ posOscX, 0.5f, 0.0f }, 0.3f, 0.6f, 1.5f, 8, DARKPURPLE);

        // -- ORBITAL --
        DrawSphereWires({ 0.0f, 1.0f, 4.0f }, 0.6f, 10, 10, GRAY);
        DrawCircle3D({ 0.0f, 1.0f, 4.0f }, radio, { 1.0f, 0.0f, 0.0f }, 90.0f, LIGHTGRAY);
        DrawLine3D({ 0.0f, 1.0f, 4.0f }, { posOrbX, 1.0f, posOrbZ + 4.0f }, GRAY);
        DrawCube({ posOrbX, 1.0f, posOrbZ + 4.0f }, 1.1f, 1.1f, 1.1f, ORANGE);
        DrawCubeWires({ posOrbX, 1.0f, posOrbZ + 4.0f }, 1.1f, 1.1f, 1.1f, MAROON);

        EndMode3D();

        // HUD
        DrawRectangle(8, 8, 500, 90, Fade(RAYWHITE, 0.75f));
        DrawText("Tutorial 2 - Cinematica 3D", 14, 12, 18, DARKGRAY);
        DrawText(TextFormat("Lineal      u = %.2f  ease = %.2f", u, ease),               14, 36, 16, DARKBLUE);
        DrawText(TextFormat("Oscilatorio x(t) = %.2f * sin(%.1f * t) = %.2f", amplitud, frecuencia, posOscX), 14, 56, 16, PURPLE);
        DrawText(TextFormat("Orbital     angulo = %.2f rad  R = %.1f", angOrb, radio),   14, 76, 16, ORANGE);
        DrawText("Camara: <- -> angulo  |  arriba/abajo zoom  |  W/S altura", 14, 680, 15, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
