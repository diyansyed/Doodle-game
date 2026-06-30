#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace sf;
using namespace std;

class Platform
{
private:
    Sprite sprite;
    bool deadly;

public:
    Platform(Texture& texture, float x, float y, bool isDeadly = false)
    {
        sprite.setTexture(texture);
        sprite.setPosition(x, y);
        sprite.setScale(1.0f, 1.0f);
        deadly = isDeadly;
    }

    void draw(RenderWindow& window)
    {
        window.draw(sprite);
    }

    FloatRect getBounds()
    {
        return sprite.getGlobalBounds();
    }

    Vector2f getPosition()
    {
        return sprite.getPosition();
    }

    void setPosition(float x, float y)
    {
        sprite.setPosition(x, y);
    }

    void move(float dx, float dy)
    {
        sprite.move(dx, dy);
    }

    bool isDeadly()
    {
        return deadly;
    }
};

class Player
{
private:
    Sprite sprite;
    float velocityY;

public:
    Player(Texture& texture)
    {
        sprite.setTexture(texture);
        sprite.setPosition(220, 500);
        sprite.setScale(1.0f, 1.0f);
        velocityY = -10;
    }

    void handleInput()
    {
        if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
        {
            sprite.move(-5, 0);
        }

        if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
        {
            sprite.move(5, 0);
        }

        Vector2f pos = sprite.getPosition();

        if (pos.x > 500)
            sprite.setPosition(-50, pos.y);

        if (pos.x < -80)
            sprite.setPosition(500, pos.y);
    }

    void applyGravity()
    {
        velocityY += 0.3f;
        sprite.move(0, velocityY);
    }

    void jump()
    {
        velocityY = -10;
    }

    void draw(RenderWindow& window)
    {
        window.draw(sprite);
    }

    FloatRect getBounds()
    {
        return sprite.getGlobalBounds();
    }

    Vector2f getPosition()
    {
        return sprite.getPosition();
    }

    void setY(float y)
    {
        sprite.setPosition(sprite.getPosition().x, y);
    }

    float getVelocityY()
    {
        return velocityY;
    }
};

class Game
{
private:
    RenderWindow window;

    Texture backgroundTexture;
    Texture playerTexture;
    Texture normalPlatformTexture;
    Texture deadPlatformTexture;

    Sprite background;

    Player* player;
    vector<Platform> platforms;

    Font font;
    Text scoreText;
    Text gameOverText;

    int score;
    bool gameOver;

public:
    Game() : window(VideoMode(500, 700), "Doodle Jump")
    {
        window.setFramerateLimit(60);

        score = 0;
        gameOver = false;

        srand(static_cast<unsigned>(time(0)));

        loadAssets();

        player = new Player(playerTexture);

        createPlatforms();
        setupText();
    }

    ~Game()
    {
        delete player;
    }

    void run()
    {
        while (window.isOpen())
        {
            handleEvents();

            if (!gameOver)
            {
                update();
            }

            render();
        }
    }

private:
    void loadAssets()
    {
        if (!backgroundTexture.loadFromFile("images/background.png"))
        {
            cout << "Error: Could not load images/background.png" << endl;
        }

        if (!playerTexture.loadFromFile("images/doodle.png"))
        {
            cout << "Error: Could not load images/doodle.png" << endl;
        }

        if (!normalPlatformTexture.loadFromFile("images/platform.png"))
        {
            cout << "Error: Could not load images/platform.png" << endl;
        }

        if (!deadPlatformTexture.loadFromFile("images/Dead_platform.png"))
        {
            cout << "Error: Could not load images/Dead_platform.png" << endl;
        }

        background.setTexture(backgroundTexture);

        float scaleX = 500.0f / backgroundTexture.getSize().x;
        float scaleY = 700.0f / backgroundTexture.getSize().y;
        background.setScale(scaleX, scaleY);
    }

    void createPlatforms()
    {
        platforms.clear();

        // Safe starting platform near bottom
        platforms.push_back(Platform(normalPlatformTexture, 210, 620, false));

        // Mix of normal and deadly platforms
        for (int i = 1; i < 10; i++)
        {
            float x = rand() % 420;
            float y = i * 70;

            // Every 4th platform is deadly
            if (i % 4 == 0)
            {
                platforms.push_back(Platform(deadPlatformTexture, x, y, true));
            }
            else
            {
                platforms.push_back(Platform(normalPlatformTexture, x, y, false));
            }
        }
    }

    void setupText()
    {
        if (!font.loadFromFile("font/arial.ttf"))
        {
            cout << "Error: Could not load font/arial.ttf" << endl;
        }

        scoreText.setFont(font);
        scoreText.setCharacterSize(45);
        scoreText.setFillColor(Color::Red);
        scoreText.setPosition(10, 10);
        scoreText.setString("Score: 0");

        gameOverText.setFont(font);
        gameOverText.setCharacterSize(45);
        gameOverText.setFillColor(Color::Red);
        gameOverText.setPosition(55, 250);
    }

    void handleEvents()
    {
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }
    }

    void update()
    {
        player->handleInput();
        player->applyGravity();

        checkPlatformCollision();
        scrollWorld();
        checkGameOver();

        scoreText.setString("Score: " + to_string(score));
        window.setTitle("Doodle Jump - Score: " + to_string(score));
    }

    void checkPlatformCollision()
    {
        for (int i = 0; i < platforms.size(); i++)
        {
            FloatRect playerBounds = player->getBounds();
            FloatRect platformBounds = platforms[i].getBounds();

            float playerBottom = playerBounds.top + playerBounds.height;
            float playerLeft = playerBounds.left;
            float playerRight = playerBounds.left + playerBounds.width;

            float platformTop = platformBounds.top;
            float platformLeft = platformBounds.left;
            float platformRight = platformBounds.left + platformBounds.width;

            bool playerIsFalling = player->getVelocityY() > 0;

            bool horizontallyOverlapping =
                playerRight > platformLeft &&
                playerLeft < platformRight;

            bool landingOnTop =
                playerBottom >= platformTop &&
                playerBottom <= platformTop + 15;

            if (playerIsFalling && horizontallyOverlapping && landingOnTop)
            {
                if (platforms[i].isDeadly())
                {
                    gameOver = true;
                    gameOverText.setString("Game Over!\nYou touched red platform!\nScore: " + to_string(score));
                }
                else
                {
                    player->jump();
                    score += 5;
                }
            }
        }
    }

    void scrollWorld()
    {
        if (player->getPosition().y < 250)
        {
            player->setY(250);

            for (int i = 0; i < platforms.size(); i++)
            {
                platforms[i].move(0, 5);

                if (platforms[i].getPosition().y > 700)
                {
                    float newX = rand() % 420;
                    platforms[i].setPosition(newX, 0);
                    score += 2;
                }
            }
        }
    }

    void checkGameOver()
    {
        if (player->getPosition().y > 700)
        {
            gameOver = true;
            gameOverText.setString("Game Over!\nYou fell down!\nScore: " + to_string(score));
        }
    }

    void render()
    {
        window.clear();

        window.draw(background);

        for (int i = 0; i < platforms.size(); i++)
        {
            platforms[i].draw(window);
        }

        player->draw(window);

        if (!gameOver)
        {
            window.draw(scoreText);
        }
        else
        {
            window.draw(gameOverText);
        }

        window.display();
    }
};

int main()
{
    Game game;
    game.run();

    return 0;
}