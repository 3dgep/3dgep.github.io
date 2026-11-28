// Part 9: Transforms and a 2D Camera
// A world that's larger than the screen, seen through a camera: a Ferris wheel whose gondolas stay level,
// coins that circle around a block and flip, and a character that walks back and forth, mirrored with
// a negative scale. The images are from Kenney's Pixel Platformer (see assets/CREDITS.md).
//
// Arrow keys or WASD: move the camera     Q and E: turn the camera     mouse wheel: zoom     R: reset the camera
// F1: show the grid of the world, and the axes and pivots of the objects
// F2: back-face culling, which hides the mirrored objects
// F3: the camera follows the character

#include <rast/Camera2D.hpp>
#include <rast/Mat3.hpp>
#include <rast/Rasterizer.hpp>
#include <rast/Sampler.hpp>
#include <rast/Surface.hpp>
#include <rast/Transform.hpp>
#include <rast/Window.hpp>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <numbers>
#include <print>

// The 18 x 18 tile in a column and a row of tiles.png.
rast::Rect Tile(int column, int row)
{
    return rast::Rect::FromSize(column * 18, row * 18, 18, 18);
}

// The 24 x 24 character in a column and a row of characters.png.
rast::Rect Character(int column, int row)
{
    return rast::Rect::FromSize(column * 24, row * 24, 24, 24);
}

// Draws a rectangle of texels from a texture as two triangles. The rectangle has the size of the texels,
// with its top-left corner at the origin of its own (local) coordinates. The matrix transforms these
// coordinates to the pixel coordinates of the screen. The corners go clockwise: top-left, top-right,
// bottom-right, bottom-left.
void DrawSprite(rast::Rasterizer& rasterizer, const rast::Mat3& localToScreen, const rast::Surface& texture,
                rast::Rect texels, rast::Vec2 position = {})
{
    const float w = static_cast<float>(texels.Width());
    const float h = static_cast<float>(texels.Height());
    const std::array corners = {
        localToScreen.TransformPoint(position),
        localToScreen.TransformPoint(position + rast::Vec2{ w, 0.0f }),
        localToScreen.TransformPoint(position + rast::Vec2{ w, h }),
        localToScreen.TransformPoint(position + rast::Vec2{ 0.0f, h }),
    };

    // The texture coordinates of the texels' corners.
    const float textureWidth = static_cast<float>(texture.Width());
    const float textureHeight = static_cast<float>(texture.Height());
    const float u0 = static_cast<float>(texels.left) / textureWidth;
    const float v0 = static_cast<float>(texels.top) / textureHeight;
    const float u1 = static_cast<float>(texels.right) / textureWidth;
    const float v1 = static_cast<float>(texels.bottom) / textureHeight;

    const rast::Vertex topLeft{ corners[0], rast::Color::White, { u0, v0 } };
    const rast::Vertex topRight{ corners[1], rast::Color::White, { u1, v0 } };
    const rast::Vertex bottomRight{ corners[2], rast::Color::White, { u1, v1 } };
    const rast::Vertex bottomLeft{ corners[3], rast::Color::White, { u0, v1 } };
    rasterizer.FillTriangle(topLeft, topRight, bottomRight, texture);
    rasterizer.FillTriangle(topLeft, bottomRight, bottomLeft, texture);
}

// The pixel that contains a point of the screen. Lines are drawn between pixels.
rast::Point ToPixel(rast::Vec2 p)
{
    return { static_cast<int>(std::floor(p.x)), static_cast<int>(std::floor(p.y)) };
}

// Draws a line between two points of the world.
void DrawWorldLine(rast::Rasterizer& rasterizer, const rast::Mat3& view, rast::Vec2 a, rast::Vec2 b,
                   rast::Color color)
{
    rasterizer.DrawLine(ToPixel(view.TransformPoint(a)), ToPixel(view.TransformPoint(b)), color);
}

// Draws the axes of an object at its pivot: its x-axis in red, and its y-axis in green.
// The columns of the matrix are where the axes go, so the axes show how the object is turned,
// scaled and mirrored.
void DrawAxes(rast::Rasterizer& rasterizer, const rast::Mat3& localToScreen, rast::Vec2 pivot)
{
    const rast::Point origin = ToPixel(localToScreen.TransformPoint(pivot));
    const rast::Point xAxis = ToPixel(localToScreen.TransformPoint(pivot + rast::Vec2{ 12.0f, 0.0f }));
    const rast::Point yAxis = ToPixel(localToScreen.TransformPoint(pivot + rast::Vec2{ 0.0f, 12.0f }));
    rasterizer.DrawLine(origin, xAxis, rast::Color::Red);
    rasterizer.DrawLine(origin, yAxis, rast::Color::Lime);
    rasterizer.FillRect(rast::Rect::FromSize(origin.x - 1, origin.y - 1, 3, 3), rast::Color::White);
}

// The grid of the world: a line along every edge of the tiles that the screen shows.
void DrawGrid(rast::Rasterizer& rasterizer, const rast::Camera2D& camera, float tileSize)
{
    // The four corners of the screen, in the world. When the camera turns, they're the corners of
    // a turned rectangle, so the grid covers the rectangle around them.
    const rast::Mat3 screenToWorld = camera.ViewMatrix().Inverse();
    const std::array corners = {
        screenToWorld.TransformPoint({ 0.0f, 0.0f }),
        screenToWorld.TransformPoint({ camera.viewportSize.x, 0.0f }),
        screenToWorld.TransformPoint(camera.viewportSize),
        screenToWorld.TransformPoint({ 0.0f, camera.viewportSize.y }),
    };
    const auto [minX, maxX] = std::ranges::minmax(corners, {}, &rast::Vec2::x);
    const auto [minY, maxY] = std::ranges::minmax(corners, {}, &rast::Vec2::y);
    const float left = std::floor(minX.x / tileSize) * tileSize;
    const float top = std::floor(minY.y / tileSize) * tileSize;
    const float right = std::ceil(maxX.x / tileSize) * tileSize;
    const float bottom = std::ceil(maxY.y / tileSize) * tileSize;

    // Too many lines would cover the whole screen.
    if ((right - left) / tileSize > 200.0f || (bottom - top) / tileSize > 200.0f)
    {
        return;
    }

    const rast::Mat3 view = camera.ViewMatrix();
    const rast::Color color{ 255, 255, 255, 64 };
    for (float x = left; x <= right; x += tileSize)
    {
        DrawWorldLine(rasterizer, view, { x, top }, { x, bottom }, color);
    }
    for (float y = top; y <= bottom; y += tileSize)
    {
        DrawWorldLine(rasterizer, view, { left, y }, { right, y }, color);
    }

    // The axes of the world, through its origin.
    DrawWorldLine(rasterizer, view, { left, 0.0f }, { right, 0.0f }, rast::Color::Red);
    DrawWorldLine(rasterizer, view, { 0.0f, top }, { 0.0f, bottom }, rast::Color::Lime);
}

int main()
{
    constexpr int width = 320;
    constexpr int height = 180;
    constexpr float tileSize = 18.0f;
    constexpr float pi = std::numbers::pi_v<float>;

    auto window = rast::Window::Create("Part 9: Transforms", width * 4, height * 4);
    if (!window)
    {
        std::println(stderr, "{}", window.error());
        return 1;
    }

    // The images are in the assets folder, next to the executable.
    const auto background = rast::Surface::Load("assets/background.png");
    const auto tiles = rast::Surface::Load("assets/tiles.png");
    const auto characters = rast::Surface::Load("assets/characters.png");
    for (const auto* image : { &background, &tiles, &characters })
    {
        if (!*image)
        {
            std::println(stderr, "{}", image->error());
            return 1;
        }
    }

    rast::Surface surface{ width, height };
    rast::Rasterizer rasterizer{ surface };

    // The ground: four rows of tiles, 60 tiles wide. The top of the ground is at y = 0 in the world,
    // so everything above the ground has a negative y.
    constexpr int groundColumns = 60;
    constexpr int groundRows = 4;

    // The camera starts between the block and the Ferris wheel, a little above the ground.
    const rast::Camera2D startCamera{ .position = { 300.0f, -60.0f },
                                      .viewportSize = { static_cast<float>(width), static_cast<float>(height) } };
    rast::Camera2D camera = startCamera;

    bool showGrid = false;
    bool cullBackFaces = false;
    bool followCharacter = false;
    std::println("Arrow keys or WASD: move    Q, E: turn    mouse wheel: zoom    R: reset");
    std::println("F1: grid and axes    F2: back-face culling    F3: follow the character");

    const auto start = std::chrono::steady_clock::now();
    float time = 0.0f;

    while (window->PollEvents())
    {
        if (window->WasKeyPressed(rast::Key::F1))
        {
            showGrid = !showGrid;
        }
        if (window->WasKeyPressed(rast::Key::F2))
        {
            cullBackFaces = !cullBackFaces;
            rasterizer.SetCullMode(cullBackFaces ? rast::CullMode::Back : rast::CullMode::None);
            std::println("Back-face culling: {}", cullBackFaces ? "on" : "off");
        }
        if (window->WasKeyPressed(rast::Key::F3))
        {
            followCharacter = !followCharacter;
        }
        if (window->WasKeyPressed(rast::Key::R))
        {
            camera = startCamera;
        }

        // The time since the last frame, at most a tenth of a second, so the camera doesn't jump.
        const float now = std::chrono::duration<float>(std::chrono::steady_clock::now() - start).count();
        const float deltaTime = std::min(now - time, 0.1f);
        time = now;

        // Move the camera along the screen's axes: "up" is up on the screen, also when the camera is turned.
        // The keys give a direction on the screen; turning it by the camera's rotation gives
        // the direction in the world. Dividing by the zoom keeps the speed the same on the screen.
        rast::Vec2 direction;
        if (window->IsKeyDown(rast::Key::Left) || window->IsKeyDown(rast::Key::A))
        {
            direction.x -= 1.0f;
        }
        if (window->IsKeyDown(rast::Key::Right) || window->IsKeyDown(rast::Key::D))
        {
            direction.x += 1.0f;
        }
        if (window->IsKeyDown(rast::Key::Up) || window->IsKeyDown(rast::Key::W))
        {
            direction.y -= 1.0f;
        }
        if (window->IsKeyDown(rast::Key::Down) || window->IsKeyDown(rast::Key::S))
        {
            direction.y += 1.0f;
        }
        constexpr float cameraSpeed = 120.0f; // Pixels per second, on the screen.
        camera.position +=
            rast::Mat3::Rotation(camera.rotation).TransformVector(direction) * (cameraSpeed * deltaTime / camera.zoom);

        if (window->IsKeyDown(rast::Key::Q))
        {
            camera.rotation -= deltaTime;
        }
        if (window->IsKeyDown(rast::Key::E))
        {
            camera.rotation += deltaTime;
        }

        // Zoom in or out around the mouse: the point of the world under the mouse stays where it is.
        const rast::Point mouse = window->MousePosition();
        const rast::Vec2 mouseOnScreen{ static_cast<float>(mouse.x) + 0.5f, static_cast<float>(mouse.y) + 0.5f };
        if (window->MouseWheel() != 0.0f)
        {
            const rast::Vec2 before = camera.ScreenToWorld(mouseOnScreen);
            camera.zoom = std::clamp(camera.zoom * std::pow(1.25f, window->MouseWheel()), 0.25f, 8.0f);
            const rast::Vec2 after = camera.ScreenToWorld(mouseOnScreen);
            camera.position += before - after;
        }

        // The character walks from x = 600 to x = 900 and back. Its sprite looks to the left,
        // so walking to the right, a scale of -1 along x mirrors it.
        constexpr float walkLeft = 600.0f;
        constexpr float walkRight = 900.0f;
        const float distance = std::fmod(40.0f * time, 2.0f * (walkRight - walkLeft));
        const bool walkingRight = distance < walkRight - walkLeft;
        const float characterX = walkingRight ? walkLeft + distance : walkRight - (distance - (walkRight - walkLeft));
        // The pivot is between its feet, at the bottom of the sprite, so it stands on the ground.
        const rast::Transform2D character{ .position = { std::round(characterX), 0.0f },
                                           .scale = { walkingRight ? -1.0f : 1.0f, 1.0f },
                                           .pivot = { 12.0f, 24.0f } };

        if (followCharacter)
        {
            camera.position = { character.position.x, -40.0f };
        }

        // The view matrix transforms the world to the screen.
        const rast::Mat3 view = camera.ViewMatrix();

        // The sky covers the whole screen, and doesn't move with the camera: it's drawn in the coordinates
        // of the screen, scaled from 48 x 144 texels to 320 x 180 pixels.
        DrawSprite(rasterizer, rast::Mat3::Scale({ width / 48.0f, height / 144.0f }), *background,
                   rast::Rect::FromSize(0, 0, 48, 144));

        // The ground. Every corner is a point of the world, transformed by the same view matrix,
        // so tiles that share a corner get exactly the same corner on the screen: no gaps between them.
        for (int row = 0; row < groundRows; ++row)
        {
            for (int column = 0; column < groundColumns; ++column)
            {
                const rast::Vec2 topLeft{ static_cast<float>(column) * tileSize, static_cast<float>(row) * tileSize };
                DrawSprite(rasterizer, view, *tiles, row == 0 ? Tile(2, 1) : Tile(2, 6), topLeft);
            }
        }

        // Trees and bushes, standing on the ground.
        for (int i = 0; i < 12; ++i)
        {
            const rast::Vec2 position{ 30.0f + 85.0f * static_cast<float>(i), -tileSize };
            DrawSprite(rasterizer, view, *tiles, i % 3 == 1 ? Tile(4, 6) : Tile(6, 6), position);
        }

        // A block that turns around its center, with four coins that circle around it. The coins are its
        // children: their transforms are in the coordinates of the block, so the block's matrix carries
        // them along. Each coin also flips around its vertical axis, with a scale along x from 1 to -1.
        const rast::Transform2D block{ .position = { 200.0f, -70.0f },
                                       .rotation = 0.5f * time,
                                       .pivot = { 9.0f, 9.0f } };
        const rast::Mat3 blockToWorld = block.ToMatrix();
        DrawSprite(rasterizer, view * blockToWorld, *tiles, Tile(10, 0));

        std::array<rast::Mat3, 4> coinsToWorld;
        for (std::size_t i = 0; i < 4; ++i)
        {
            const float angle = static_cast<float>(i) * 0.5f * pi;
            const rast::Vec2 offset = rast::Vec2{ std::cos(angle), std::sin(angle) } * 24.0f;
            const rast::Transform2D coin{ .position = block.pivot + offset,
                                          .scale = { std::cos(3.0f * time), 1.0f },
                                          .pivot = { 9.0f, 9.0f } };
            coinsToWorld[i] = blockToWorld * coin.ToMatrix();
            DrawSprite(rasterizer, view * coinsToWorld[i], *tiles, Tile(11, 7));
        }

        // A Ferris wheel: a hub that turns, and four gondolas that hang from it. A gondola is a child of the hub,
        // so it moves along with it, but it turns back by the hub's rotation, so it stays level.
        const rast::Transform2D hub{ .position = { 400.0f, -72.0f },
                                     .rotation = 0.4f * time,
                                     .pivot = { 18.0f, 18.0f } };
        const rast::Mat3 hubToWorld = hub.ToMatrix();
        constexpr float wheelRadius = 48.0f;

        // The legs of the wheel, from the hub to the ground, and its spokes.
        const rast::Color wood = rast::Color::SaddleBrown;
        DrawWorldLine(rasterizer, view, hub.position, hub.position + rast::Vec2{ -40.0f, 72.0f }, wood);
        DrawWorldLine(rasterizer, view, hub.position, hub.position + rast::Vec2{ 40.0f, 72.0f }, wood);
        std::array<rast::Mat3, 4> gondolasToWorld;
        for (std::size_t i = 0; i < 4; ++i)
        {
            const float angle = static_cast<float>(i) * 0.5f * pi;
            const rast::Vec2 rim = hub.pivot + rast::Vec2{ std::cos(angle), std::sin(angle) } * wheelRadius;
            DrawWorldLine(rasterizer, view * hubToWorld, hub.pivot, rim, wood);

            // The gondola hangs from the middle of its top edge.
            const rast::Transform2D gondola{ .position = rim, .rotation = -hub.rotation, .pivot = { 27.0f, 0.0f } };
            gondolasToWorld[i] = hubToWorld * gondola.ToMatrix();
        }
        DrawSprite(rasterizer, view * hubToWorld, *tiles, rast::Rect::FromSize(13 * 18, 4 * 18, 36, 36));
        for (const rast::Mat3& gondolaToWorld : gondolasToWorld)
        {
            DrawSprite(rasterizer, view * gondolaToWorld, *tiles, rast::Rect::FromSize(8 * 18, 2 * 18, 54, 18));
        }

        // The character, with two frames of animation.
        const int frame = static_cast<int>(6.0f * time) % 2;
        const rast::Mat3 characterToWorld = character.ToMatrix();
        DrawSprite(rasterizer, view * characterToWorld, *characters, Character(frame, 0));

        // The tile under the mouse: the mouse's position in the world tells us which tile it is.
        const rast::Vec2 mouseInWorld = camera.ScreenToWorld(mouseOnScreen);
        const float tileX = std::floor(mouseInWorld.x / tileSize) * tileSize;
        const float tileY = std::floor(mouseInWorld.y / tileSize) * tileSize;
        const std::array tileCorners = { rast::Vec2{ tileX, tileY }, rast::Vec2{ tileX + tileSize, tileY },
                                         rast::Vec2{ tileX + tileSize, tileY + tileSize },
                                         rast::Vec2{ tileX, tileY + tileSize } };
        for (std::size_t i = 0; i < 4; ++i)
        {
            DrawWorldLine(rasterizer, view, tileCorners[i], tileCorners[(i + 1) % 4], rast::Color::Yellow);
        }

        if (showGrid)
        {
            rasterizer.SetBlendState(rast::BlendState::AlphaBlend());
            DrawGrid(rasterizer, camera, tileSize);
            rasterizer.SetBlendState(rast::BlendState::Opaque());

            DrawAxes(rasterizer, view * blockToWorld, block.pivot);
            for (const rast::Mat3& coinToWorld : coinsToWorld)
            {
                DrawAxes(rasterizer, view * coinToWorld, { 9.0f, 9.0f });
            }
            DrawAxes(rasterizer, view * hubToWorld, hub.pivot);
            for (const rast::Mat3& gondolaToWorld : gondolasToWorld)
            {
                DrawAxes(rasterizer, view * gondolaToWorld, { 27.0f, 0.0f });
            }
            DrawAxes(rasterizer, view * characterToWorld, character.pivot);
        }

        window->Present(surface);
    }

    return 0;
}
