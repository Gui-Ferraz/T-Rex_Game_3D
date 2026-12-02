
#include <SFML/Graphics.hpp>

#include "game/GameState.hpp"
#include "game/ObstacleManager.hpp"
#include "game/Player.hpp"
#include "game/Sun.hpp"
#include "graphics/MeshFactory.hpp"
#include "graphics/Renderer.hpp"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

const int WIDTH = 1400;
const int HEIGHT = 650;

const Color BACKGROUND(91, 169, 244);

int main()
{
    // SFML
    sf::RenderWindow window(
        sf::VideoMode({ WIDTH, HEIGHT}),
        "TRex3D - Software Renderer"
    );

    sf::Font font;
    if (!font.openFromFile("assets/Blockblueprint.ttf"))
    {
        std::cerr << "Font missing.\n";
        return 1;
    }

    window.setFramerateLimit(60);

    sf::Texture texture(sf::Vector2u(WIDTH, HEIGHT));
    texture.setSmooth(false);
    sf::Sprite sprite(texture);

    Framebuffer framebuffer(WIDTH, HEIGHT);
    ZBuffer zbuffer(WIDTH, HEIGHT);

    // Pixel buffer used to transfer framebuffer data to SFML
    std::vector<std::uint8_t> pixels(WIDTH * HEIGHT * 4);

    // Game
    float survivalTime = 0.0f;
    int score = 0;
    GameState gameState = GameState::Playing;

    // Game over message
    sf::Text gameoverText(font, "GAME OVER!");
    gameoverText.setCharacterSize(62);
    gameoverText.setFillColor(sf::Color::Red);
    sf::FloatRect bounds = gameoverText.getLocalBounds();
    gameoverText.setOrigin({
        bounds.position.x + bounds.size.x / 2.0f,
        bounds.position.y + bounds.size.y / 2.0f
    });
    gameoverText.setPosition({WIDTH / 2.0f, HEIGHT / 2.0f});

    Camera camera;
    Viewport viewport(WIDTH, HEIGHT);

    // Sun and light
    Sun sun;
    Light sunLight;
    sunLight.color = Color(255, 255, 220);

    // Scene and lighting
    Scene scene;
    scene.ambientLight = Color(51, 51, 51);
    scene.lights.push_back(sunLight);

    // Ground
    Mesh ground = createCubeMesh();

    Transform groundTransform;
    groundTransform.position = Vector3(0.0f, -4.5f, 0.0f);
    groundTransform.scale = Vector3(30.0f, 3.0f, 8.0);

    Material groundMaterial;
    groundMaterial.ambient = Vector3(0.45f, 0.36f, 0.22f);
    groundMaterial.diffuse = Vector3(0.65f, 0.52f, 0.32f);
    groundMaterial.specular = Vector3(0.0f, 0.0f, 0.0f);
    groundMaterial.shininess = 1.0f;

    // T-Rex
    Player player;

    // Cactus
    ObstacleManager obstacleManager;

    sf::Clock clock;

    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();
        deltaTime = std::min(deltaTime, 0.05f); // Avoid extra jumps after pauses or glitches

        if (gameState == GameState::Playing)
        {
            sun.update(deltaTime);
            sunLight.position = sun.transform.position;
            scene.lights.clear();
            scene.lights.push_back(sunLight);

            player.update(deltaTime);
            obstacleManager.update(deltaTime);

            survivalTime += deltaTime;
            score = static_cast<int>(survivalTime * 10.0f);

            if (obstacleManager.checkCollision(player))
            {
                gameState = GameState::GameOver;
            }
        }

        // Process events
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Space)
                {
                    if (gameState == GameState::Playing)
                    {
                        player.jump();
                    }
                    else if (gameState == GameState::GameOver)
                    {
                        sun.reset();
                        player.reset();
                        obstacleManager.reset();

                        survivalTime = 0.0f;
                        score = 0;

                        gameState = GameState::Playing;
                    }
                }                    
            }
        }

        if (!window.isOpen())
            break;

        // Clear rendering buffers
        //framebuffer.clear(BACKGROUND);
        framebuffer.clearGradient(Color(90, 170, 235), Color(190, 220, 240));
        zbuffer.clear();

        // Render 3D scene
        Renderer::renderMesh(
            framebuffer,
            zbuffer,
            sun.mesh,
            sun.transform,
            camera,
            viewport
        );
        Renderer::renderMesh(
            framebuffer,
            zbuffer,
            ground,
            groundTransform,
            groundMaterial,
            camera,
            viewport,
            scene
        );
        Renderer::renderMesh(
            framebuffer,
            zbuffer,
            player.mesh,
            player.transform,
            player.material,
            camera,
            viewport,
            scene
        );
        for (const Obstacle& obstacle : obstacleManager.obstacles)
        {
            Renderer::renderMesh(
                framebuffer,
                zbuffer,
                obstacle.mesh,
                obstacle.transform,
                obstacle.material,
                camera,
                viewport,
                scene
            );
        }

        // Convert framebuffer pixels to RGBA byte array
        const auto& framebufferPixels = framebuffer.getPixels();

        for (std::size_t i = 0; i < framebufferPixels.size(); ++i)
        {
            const Color& color = framebufferPixels[i];

            pixels[i * 4 + 0] = color.r;
            pixels[i * 4 + 1] = color.g;
            pixels[i * 4 + 2] = color.b;
            pixels[i * 4 + 3] = color.a;
        }

        // Update SFML texture
        texture.update(pixels.data());

        // Display framebuffer
        window.clear();
        window.draw(sprite);

        // Show score
        sf::Text scoreText(font, "Score: " + std::to_string(score));
        scoreText.setCharacterSize(32);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition({20, 20});
        window.draw(scoreText);

        if (gameState == GameState::GameOver)
        {
            // Game over msg
            window.draw(gameoverText);
        }

        window.display();
    }

    return 0;
}
