// FinalProject_PacMan_Moor1318.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFPhysics.h>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;
using namespace sf;

//settings for maze
const int TILE_SIZE = 32;
const int ROWS = 20;
const int COLS = 20;

//maze layout
string maze[ROWS] = {
    "####################",
    "#                  #",
    "# ### ###  ### ### #",
    "# ### ###  ### ### #",
    "#                  #",
    "# ### # #### # ### #",
    "#     #      #     #",
    "##### ###  ### #####",
    "#     #      #     #",
    "# ### #      # ### #",
    "#     #      #     #",
    "##### ######## #####",
    "#                  #",
    "# ### ###  ### ### #",
    "#   #          #   #",
    "### # # #### # # ###",
    "#     #      #     #",
    "# #######  ####### #",
    "#                  #",
    "####################"
};

//check if touching wall
bool checkCollision(Sprite& pacman,
    vector<RectangleShape>& walls)
{
    for (int i = 0; i < walls.size(); i++)
    {
        if (pacman.getGlobalBounds().intersects(
            walls[i].getGlobalBounds()))
        {
            return true;
        }
    }

    return false;
}

//check if ghost can enter tile
bool canGhostMove(int row, int col)
{
    if (row < 0 || row >= ROWS ||
        col < 0 || col >= COLS)
    {
        return false;
    }

    return maze[row][col] == ' ';
}

int main()
{
    //create window
    RenderWindow window(VideoMode(640, 640), "Pac-Man");
    window.setFramerateLimit(60);

    //store maze walls
    vector<RectangleShape> walls;

    //create walls
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            if (maze[row][col] == '#')
            {
                RectangleShape wall;

                wall.setSize(Vector2f(TILE_SIZE, TILE_SIZE));

                wall.setPosition(
                    col * TILE_SIZE,
                    row * TILE_SIZE
                );

                wall.setFillColor(Color(16, 20, 73));
                wall.setOutlineColor(Color(53, 75, 255));
                wall.setOutlineThickness(-1.0f);

                walls.push_back(wall);
            }
        }
    }

    //store dots
    vector<CircleShape> dots;

    //create dots throughout maze
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            //only walkable tiles
            if (maze[row][col] == ' ')
            {
                //skip starting position
                if (row == 14 && col == 9)
                {
                    continue;
                }

                //small circle
                CircleShape dot(3.0f);

                //set color for dot
                dot.setFillColor(Color(255, 220, 180));

                //center dot in tile
                dot.setPosition(
                    col * TILE_SIZE + 13,
                    row * TILE_SIZE + 13
                );

                dots.push_back(dot);
            }
        }
    }

    //check how many dots were created
    std::cout << "Dots created: "
        << dots.size() << std::endl;

    //store powerup pellets
    vector<CircleShape> powerPellets;

    //powerup locations
    int powerRows[4] = { 1, 1, 18, 18 };
    int powerCols[4] = { 1, 18, 1, 18 };

    //create powerup pellets
    for (int i = 0; i < 4; i++)
    {
        CircleShape pellet(7.0f);

        pellet.setFillColor(Color(255, 215, 100));
        pellet.setOutlineColor(Color::White);
        pellet.setOutlineThickness(1.0f);

        pellet.setPosition(
            powerCols[i] * TILE_SIZE + 9,
            powerRows[i] * TILE_SIZE + 9
        );

        powerPellets.push_back(pellet);
    }

    //store textures
    Texture pacmanTextures[4][3];

    string directions[4] = {
        "right", "left", "up", "down"
    };

    string mouths[3] = {
        "closed", "mid", "open"
    };

    //load images
    for (int d = 0; d < 4; d++)
    {
        for (int m = 0; m < 3; m++)
        {
            string filename = "images/pacman"
                + directions[d]
                + "_mouth"
                + mouths[m]
                + ".png";

            if (!pacmanTextures[d][m].loadFromFile(filename))
            {
                std::cout << "Error loading: " << filename << endl;
                return 1;
            }

            pacmanTextures[d][m].setSmooth(false);
        }
    }

    //create pacman!
    Sprite pacman;
    pacman.setTexture(pacmanTextures[0][0]);

    //resize him!
    pacman.setScale(
        24.0f / pacmanTextures[0][0].getSize().x,
        24.0f / pacmanTextures[0][0].getSize().y
    );

    //starting position is walkable?
    pacman.setPosition(
        9 * TILE_SIZE + 4,
        14 * TILE_SIZE + 4
    );

    //movement
    float speed = 2.0f;
    int direction = 0;
    int nextDirection = 0;
    bool moving = false;

    //directions
    Vector2f movement[4] = {
        Vector2f(speed, 0),
        Vector2f(-speed, 0),
        Vector2f(0, -speed),
        Vector2f(0, speed)
    };

    //random number generator
    srand(static_cast<unsigned int>(time(nullptr)));

    //ghost textures and sprites
    Texture ghostTextures[4];
    Sprite ghosts[4];

    string ghostNames[4] = {
        "blinky",
        "pinky",
        "inky",
        "clyde"
    };

    //ghost starting positions
    int ghostRows[4] = { 1, 4, 12, 18 };
    int ghostCols[4] = { 1, 18, 1, 18 };

    //ghost movement variables
    int ghostDirections[4] = { 0, 1, 0, 1 };
    int ghostTargetRows[4];
    int ghostTargetCols[4];

    float ghostSpeed = 1.0f;

    //load ghost images
    for (int i = 0; i < 4; i++)
    {
        string filename = "images/"
            + ghostNames[i] + ".png";

        if (!ghostTextures[i].loadFromFile(filename))
        {
            std::cout << "Error loading: "
                << filename << std::endl;
            return 1;
        }

        ghostTextures[i].setSmooth(false);
        ghosts[i].setTexture(ghostTextures[i]);

        //resize ghosts to fit maze
        ghosts[i].setScale(
            24.0f / ghostTextures[i].getSize().x,
            24.0f / ghostTextures[i].getSize().y
        );

        //position ghosts
        ghosts[i].setPosition(
            ghostCols[i] * TILE_SIZE + 4,
            ghostRows[i] * TILE_SIZE + 4
        );

        ghostTargetRows[i] = ghostRows[i];
        ghostTargetCols[i] = ghostCols[i];
    }

    //loud sfx
    SoundBuffer soundBuffers[8];
    Sound sounds[8];
    const string soundFiles[8] = {
        "start", "dot", "powerup", "ghost_move",
        "ghost_blue", "ghost_eat", "death", "win"
    };
    for (int i = 0; i < 8; i++)
    {
        string filename = "sfx/" + soundFiles[i] + ".wav";
        if (soundBuffers[i].loadFromFile(filename))
            sounds[i].setBuffer(soundBuffers[i]);
        else
            std::cout << "Error loading sound: " << filename << endl;
    }
    sounds[3].setLoop(true);
    sounds[4].setLoop(true);
    sounds[3].setVolume(20.0f);
    sounds[4].setVolume(30.0f);
    sounds[1].setVolume(50.0f);
    sounds[0].play();

    //ghost spawn timer
    Clock ghostSpawnClock;
    bool ghostsActive = false;

    //ghost movement directions
    int ghostRowChange[4] = { 0, 0, -1, 1 };
    int ghostColChange[4] = { 1, -1, 0, 0 };

    //game variables
    int score = 0;
    int lives = 3;

    bool gameWon = false;
    bool gameOver = false;

    //temporary protection after respawning
    Clock respawnClock;
    bool invincible = false;

    //power-up variables, 0 = none, 1 = eat ghosts, 2 = speed boost, 3 = freeze ghosts
    int activePower = 0;
    float powerDuration = 0.0f;

    Clock powerClock;

    string powerName = "None";

    //track ghosts for if eaten
    bool ghostEaten[4] = {
        false, false, false, false
    };

    //animation
    Clock animationClock;
    int animationFrame = 0;
    int mouthFrames[4] = { 0, 1, 2, 1 };

    //main loop
    while (window.isOpen())
    {
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }
        }

        //controls
        if (Keyboard::isKeyPressed(Keyboard::D) ||
            Keyboard::isKeyPressed(Keyboard::Right))
        {
            nextDirection = 0;
            moving = true;
        }
        else if (Keyboard::isKeyPressed(Keyboard::A) ||
            Keyboard::isKeyPressed(Keyboard::Left))
        {
            nextDirection = 1;
            moving = true;
        }
        else if (Keyboard::isKeyPressed(Keyboard::W) ||
            Keyboard::isKeyPressed(Keyboard::Up))
        {
            nextDirection = 2;
            moving = true;
        }
        else if (Keyboard::isKeyPressed(Keyboard::S) ||
            Keyboard::isKeyPressed(Keyboard::Down))
        {
            nextDirection = 3;
            moving = true;
        }


        //check if powerup expired
        if (activePower != 0 &&
            powerClock.getElapsedTime().asSeconds()
            >= powerDuration)
        {
            activePower = 0;
            powerName = "None";

            //restore eaten ghosts
            for (int i = 0; i < 4; i++)
            {
                ghostEaten[i] = false;
            }
        }

        //check if pacman collects powerup
        if (!gameWon && !gameOver)
        {
            for (int i = 0; i < powerPellets.size();)
            {
                if (pacman.getGlobalBounds().intersects(
                    powerPellets[i].getGlobalBounds()))
                {
                    powerPellets.erase(
                        powerPellets.begin() + i
                    );

                    score += 50;

                    //restore previously eaten ghosts
                    for (int g = 0; g < 4; g++)
                    {
                        ghostEaten[g] = false;
                    }

                    //randomly select one of three powers
                    activePower = rand() % 3 + 1;

                    powerClock.restart();
                    if (activePower != 1)
                        sounds[2].play();

                    if (activePower == 1)
                    {
                        powerName = "Eat Ghosts";
                        powerDuration = 8.0f;
                    }
                    else if (activePower == 2)
                    {
                        powerName = "Speed Boost";
                        powerDuration = 8.0f;
                    }
                    else if (activePower == 3)
                    {
                        powerName = "Freeze Ghosts";
                        powerDuration = 5.0f;
                    }

                    std::cout << "Power-up: "
                        << powerName << std::endl;
                }
                else
                {
                    i++;
                }
            }
        }

        //update pac's speed
        if (activePower == 2)
        {
            speed = 3.0f;
        }
        else
        {
            speed = 2.0f;
        }

        //update movement with current speed
        movement[0] = Vector2f(speed, 0);
        movement[1] = Vector2f(-speed, 0);
        movement[2] = Vector2f(0, -speed);
        movement[3] = Vector2f(0, speed);


        bool actuallyMoving = false;

        if (moving && !gameWon && !gameOver)
        {
            //remember pos
            Vector2f oldPosition = pacman.getPosition();

            //check for turning
            pacman.move(movement[nextDirection]);

            if (!checkCollision(pacman, walls))
            {
                direction = nextDirection;
            }

            //return to original position
            pacman.setPosition(oldPosition);

            //move in current direction
            pacman.move(movement[direction]);

            //stop if touch wall
            if (checkCollision(pacman, walls))
            {
                pacman.setPosition(oldPosition);
            }
            else
            {
                actuallyMoving = true;
            }
        }

        //animate mouth
        if (actuallyMoving &&
            animationClock.getElapsedTime().asSeconds() >= 0.08f)
        {
            animationFrame++;

            if (animationFrame >= 4)
            {
                animationFrame = 0;
            }

            animationClock.restart();
        }

        //update texture
        pacman.setTexture(
            pacmanTextures[direction][mouthFrames[animationFrame]],
            true
        );

        //activate ghosts after 5 secs
        if (ghostSpawnClock.getElapsedTime().asSeconds() >= 5.0f)
        {
            ghostsActive = true;
        }

        //remove temporary invincibility
        if (invincible &&
            respawnClock.getElapsedTime().asSeconds() >= 3.0f)
        {
            invincible = false;
        }

        //ghost movement
        if (ghostsActive && !gameWon && !gameOver && activePower != 3)
        {
            for (int i = 0; i < 4; i++)
            {

                //skip eaten ghosts
                if (ghostEaten[i])
                {
                    continue;
                }

                //find ghost's target position
                Vector2f targetPosition(
                    ghostTargetCols[i] * TILE_SIZE + 4,
                    ghostTargetRows[i] * TILE_SIZE + 4
                );

                Vector2f position = ghosts[i].getPosition();

                //choose a new direction at tile centers
                if (position == targetPosition)
                {
                    ghostRows[i] = ghostTargetRows[i];
                    ghostCols[i] = ghostTargetCols[i];

                    vector<int> possibleDirections;

                    //check all four directions
                    for (int d = 0; d < 4; d++)
                    {
                        int nextRow = ghostRows[i]
                            + ghostRowChange[d];

                        int nextCol = ghostCols[i]
                            + ghostColChange[d];

                        if (canGhostMove(nextRow, nextCol))
                        {
                            possibleDirections.push_back(d);
                        }
                    }

                    //choose ghost direction
                    if (!possibleDirections.empty())
                    {
                        //start with a random direction
                        int chosenDirection = possibleDirections[
                            rand() % possibleDirections.size()
                        ];

                        //find pacmans tile
                        int pacmanRow = static_cast<int>(
                            pacman.getPosition().y + 12
                            ) / TILE_SIZE;

                        int pacmanCol = static_cast<int>(
                            pacman.getPosition().x + 12
                            ) / TILE_SIZE;

                        //distance between ghost and pacman
                        int distance =
                            abs(pacmanRow - ghostRows[i]) +
                            abs(pacmanCol - ghostCols[i]);

                        //chase nearby pacman or run away
                        if (distance <= 5 || activePower == 1)
                        {
                            int bestDistance;

                            if (activePower == 1)
                                bestDistance = -1;
                            else
                                bestDistance = 9999;

                            //check each available direction
                            for (int d : possibleDirections)
                            {
                                int nextRow = ghostRows[i]
                                    + ghostRowChange[d];

                                int nextCol = ghostCols[i]
                                    + ghostColChange[d];

                                int newDistance =
                                    abs(pacmanRow - nextRow) +
                                    abs(pacmanCol - nextCol);

                                //run away when vulnerable
                                if (activePower == 1)
                                {
                                    if (newDistance > bestDistance)
                                    {
                                        bestDistance = newDistance;
                                        chosenDirection = d;
                                    }
                                }

                                //otherwise chase pacman
                                else
                                {
                                    if (newDistance < bestDistance)
                                    {
                                        bestDistance = newDistance;
                                        chosenDirection = d;
                                    }
                                }
                            }
                        }

                        //update direction - ghosts
                        ghostDirections[i] = chosenDirection;

                        ghostTargetRows[i] = ghostRows[i]
                            + ghostRowChange[ghostDirections[i]];

                        ghostTargetCols[i] = ghostCols[i]
                            + ghostColChange[ghostDirections[i]];
                    }
                }

                //move ghost toward next tile
                targetPosition = Vector2f(
                    ghostTargetCols[i] * TILE_SIZE + 4,
                    ghostTargetRows[i] * TILE_SIZE + 4
                );

                position = ghosts[i].getPosition();

                if (position.x < targetPosition.x)
                    position.x += ghostSpeed;

                else if (position.x > targetPosition.x)
                    position.x -= ghostSpeed;

                if (position.y < targetPosition.y)
                    position.y += ghostSpeed;

                else if (position.y > targetPosition.y)
                    position.y -= ghostSpeed;

                ghosts[i].setPosition(position);

                //check collision with pacman
                if (pacman.getGlobalBounds().intersects(
                    ghosts[i].getGlobalBounds()))
                {
                    //eat ghost if powerup is active
                    if (activePower == 1)
                    {
                        ghostEaten[i] = true;
                        score += 200;
                        sounds[5].play();

                        continue;
                    }

                    //ignore collision while invincible
                    if (invincible)
                    {
                        continue;
                    }

                    lives--;
                    sounds[6].play();

                    //check if player has lost
                    if (lives <= 0)
                    {
                        gameOver = true;
                        moving = false;

                        std::cout << "GAME OVER!"
                            << std::endl;
                    }
                    else
                    {
                        //respawn pacman
                        pacman.setPosition(
                            9 * TILE_SIZE + 4,
                            14 * TILE_SIZE + 4
                        );

                        moving = false;
                        invincible = true;
                        respawnClock.restart();
                    }

                    break;
                }
            }
        }

        //check if collect dot
        if (!gameWon && !gameOver)
        {
            for (int i = 0; i < dots.size();)
            {
                if (pacman.getGlobalBounds().intersects(
                    dots[i].getGlobalBounds()))
                {
                    //remove dot
                    dots.erase(dots.begin() + i);

                    //increase score
                    score += 10;
                    sounds[1].play();
                }
                else
                {
                    i++;
                }
            }

            //check if all dots collected
            if (dots.empty())
            {
                gameWon = true;
                sounds[7].play();
                moving = false;

                std::cout << "YOU WIN!" << endl;
                std::cout << "Final Score: " << score << endl;
            }
        }

        //switch backrgound sounds / win state
        bool audioActive = ghostsActive && !gameWon && !gameOver &&
            sounds[0].getStatus() != Sound::Playing &&
            sounds[6].getStatus() != Sound::Playing;
        bool normalAudio = audioActive && activePower != 1 && activePower != 3;
        bool blueAudio = audioActive && activePower == 1;
        if (!normalAudio) sounds[3].stop();
        if (!blueAudio) sounds[4].stop();
        if (normalAudio && sounds[3].getStatus() != Sound::Playing)
            sounds[3].play();
        if (blueAudio && sounds[4].getStatus() != Sound::Playing)
            sounds[4].play();

        //window title updates with score
        if (gameOver)
        {
            window.setTitle(
                "Pac-Man | GAME OVER | Final Score: "
                + to_string(score)
            );
        }
        else if (gameWon)
        {
            window.setTitle(
                "Pac-Man | YOU WIN! | Final Score: "
                + to_string(score)
            );
        }
        else
        {
            window.setTitle(
                "Pac-Man | Score: "
                + to_string(score)
                + " | Lives: "
                + to_string(lives)
                + " | Dots Left: "
                + to_string(dots.size())
                + " | Power: "
                + powerName
            );
        }
        //draw game
        window.clear(Color::Black);

        //draw walls
        for (int i = 0; i < walls.size(); i++)
        {
            window.draw(walls[i]);
        }

        //draw remaining dots
        for (int i = 0; i < dots.size(); i++)
        {
            window.draw(dots[i]);
        }

        //draw special power-up pellets
        for (int i = 0; i < powerPellets.size(); i++)
        {
            window.draw(powerPellets[i]);
        }


        //draw ghosts
        if (ghostsActive)
        {
            for (int i = 0; i < 4; i++)
            {
                //do not draw eaten ghosts
                if (ghostEaten[i])
                {
                    continue;
                }

                //ghost eating appearance
                if (activePower == 1)
                {
                    ghosts[i].setColor(
                        Color(100, 100, 255)
                    );
                }

                //frozen ghost appearance
                else if (activePower == 3)
                {
                    ghosts[i].setColor(
                        Color(150, 220, 255, 180)
                    );
                }

                //normal appearance
                else
                {
                    ghosts[i].setColor(Color::White);
                }

                window.draw(ghosts[i]);
            }
        }


        //make pacman flash when invincible
        if (invincible)
        {
            int flash = respawnClock.getElapsedTime()
                .asMilliseconds() / 150;

            if (flash % 2 == 0)
            {
                pacman.setColor(Color(255, 255, 255, 100));
            }
            else
            {
                pacman.setColor(Color::White);
            }
        }
        else
        {
            pacman.setColor(Color::White);
        }

        //draw pacman
        window.draw(pacman);

        window.display();
    }

    return 0;
}