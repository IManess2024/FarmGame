#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <array>
#include <optional>
#include <cmath>

// This function takes the given parameters to generate sprites!

sf::Sprite createSprite(const sf::Texture &texture,
                        sf::Vector2f position,
                        sf::Vector2f scale,
                        std::optional<sf::IntRect> textureRectangle = std::nullopt)
{
    sf::Sprite sprite(texture);
    sprite.setPosition(position);
    sprite.setScale(scale);

    if (textureRectangle)
    {
        sprite.setTextureRect(*textureRectangle);
    }

    return sprite;
}

// Each animation frame in the sprite sheet is 32 pixels wide and 32 pixels tall.
sf::Vector2i framesize(32, 32);

// Size of one bull animation frame in the bull sprite sheet.
sf::Vector2i bullsize(64, 64);

// Size of one chick animation frame in the chick sprite sheet.
sf::Vector2i chicksize(16, 16);

// This is how long one animation frame stays on screen before switching.
float animationFrameTime = 0.12f;

// This is the timer for the farmer's movement.
sf::Vector2f farmerMove({1.f, 0.f});
int farmerDirectionRow = 2; // Side-facing row.
float farmerTimer = 0.f;
float farmerSpeed = 40.f;

float farmerAnimationTimer = 0.f;
int farmerAnimationFrame = 0;

// Right and left use the side-facing animation row.
// Down uses row 0; up uses row 1.
std::array<int, 4> farmerDirectionRows = {
    2, // right
    2, // left
    0, // down
    1  // up
};

// This function handles overlapping between player and environment blocks
struct Rect
{
    float x, y, width, height;
};

bool overlaps(const Rect &a, const Rect &b)
{
    return a.x < b.x + b.width &&
           a.x + a.width > b.x &&
           a.y < b.y + b.height &&
           a.y + a.height > b.y;
};

// This function chooses a new random direction for an animal.
void chooseRandomDirection(

    // This is the animal's movement direction. The function will change it.
    sf::Vector2f &movement,

    // This stores which animation row the animal should show. The function will change it.
    int &directionRow,

    // This is the animal's countdown timer. The function resets it.
    float &timer,

    // This is the list of possible movement directions.
    const std::array<sf::Vector2f, 4> &directions,

    // This is the matching list of animation-row numbers.
    const std::array<int, 4> &directionRows)
{
    // Pick a random whole number: 0, 1, 2, or 3.
    int choice = std::rand() % 4;

    // Give the animal the direction at that number in the directions list.
    movement = directions[choice];

    // Give the animal the matching animation row.
    directionRow = directionRows[choice];

    // Set a new random wait time from 1 to just under 3 seconds.
    timer = 1.f + (std::rand() % 200) / 100.f;
}

// This function tells the farmer to get cookin

void chaseDirection(

    // This is the farmer's movement direction. The function will change it.
    sf::Vector2f &movement,

    // This stores which animation row the farmer should show. The function will change it.
    int &directionRow,

    // This is the list of possible movement directions.
    const std::array<sf::Vector2f, 4> &directions,

    // This is the timer for the farmer
    float &timer,

    // This is the matching list of animation-row numbers.
    const std::array<int, 4> &directionRows,

    // This is the vector between Turkey and Farmer.
    const sf::Vector2f &visualDistance)
{
    // farmer direction

    if (visualDistance.x == 0.f && visualDistance.y == 0.f)
    {
        return;
    }
    else
    {
        int direction;
        if (std::abs(visualDistance.x) >= std::abs(visualDistance.y))
        {
            if (visualDistance.x > 0.f)
            {
                direction = 0.f;
            }
            else
            {
                direction = 1.f;
            }
        }
        else
        {
            if (visualDistance.y > 0.f)
            {
                direction = 2.f;
            }
            else
            {
                direction = 3.f;
            }
        }
        movement = directions[direction];
        directionRow = directionRows[direction];
        timer = 0.5f;
    }
}

int main()
{
    // initialize randomizer
    std::srand(std::time(0));

    // Create the game window with a size of 800 by 600 pixels.
    sf::RenderWindow window(sf::VideoMode({800, 600}), "FarmGame");

    // Limit the game to 60 frames per second so movement stays smooth and stable.
    window.setFramerateLimit(60);

    const int worldwidth = 2000;
    const int worldheight = 1600;
    sf::View Camera = window.getDefaultView();

    // Here I am putting in music! I am using an old track from my college days-
    //  to be replaced with something more chiptuney
    //  for final game.

    // sf::Music backgroundMusic;

    // if (!backgroundMusic.openFromFile("/Users/ike/git/FarmGame/audio/ChickenGameLoop.wav"))
    // {
    //     std::cout << "ERROR! CANNOT FIND MUSIC!!" << std::endl;

    //     return 555;

    // }

    // backgroundMusic.play();

    // Textures for farmer
    sf::Texture farmerWalkTexture;

    if (!farmerWalkTexture.loadFromFile(
            "Textures/Farm RPG FREE 16x16 - Tiny Asset Pack/Character/Walk.png"))
    {
        std::cout << "Could not load farmer walking texture\n";
        return 10;
    }

    // Making the Guy's house

    sf::Texture house_sprite_sheet;

    // Loading sprite sheet from textures folder

    if (!house_sprite_sheet.loadFromFile("/Users/ike/git/FarmGame/Textures/Farm RPG FREE 16x16 - Tiny Asset Pack/Objects/House.png"))
    {
        // If the file cannot be loaded, print an error message.
        std::cout << "ERROR" << std::endl;

        // Stop the program because the turkey sprite cannot be drawn without this texture.
        return 9;
    }

    // Farmer sprite loading
    sf::Vector2i farmerFrameSize(32, 32);

    sf::Sprite farmer = createSprite(
        farmerWalkTexture,                   // Farmer walking texture.
        {900.f, 400.f},                      // Starting world position.
        {1.7f, 1.7f},                        // Display scale.
        sf::IntRect({0, 0}, farmerFrameSize) // First animation frame.
    );

    // This texture stores the full turkey sprite sheet image in memory.
    sf::Texture turkey_sprite_sheet;

    // Load the turkey sprite sheet from the Textures folder.
    if (!turkey_sprite_sheet.loadFromFile("Textures/Turkey_animation_with_shadow.png"))
    {
        // If the file cannot be loaded, print an error message.
        std::cout << "ERROR" << std::endl;

        // Stop the program because the turkey sprite cannot be drawn without this texture.
        return 1;
    }

    // grass sprite loading

    sf::Texture grass_sprite_sheet;

    if (!grass_sprite_sheet.loadFromFile("Textures/1 Tiles/FieldsTile_38.png"))
    {
        std::cout << "ERROR" << std::endl;

        return 2;
    }
    sf::Sprite grass(grass_sprite_sheet);

    sf::Texture grass_particle;
    if (!grass_particle.loadFromFile("Textures/2 Objects/5 Grass/3.png"))
    {
        std::cout << "ERROR" << std::endl;

        return 3;
    }
    sf::Sprite smallgrass(grass_particle);
    smallgrass.setScale({2.0f, 2.0f});

    // grass particle locations

    std::array<sf::Vector2f, 40> grassPositions = {
        sf::Vector2f({120.f, 90.f}),
        sf::Vector2f({620.f, 160.f}),
        sf::Vector2f({380.f, 430.f}),
        sf::Vector2f({890.f, 120.f}),
        sf::Vector2f({1120.f, 280.f}),
        sf::Vector2f({1480.f, 180.f}),
        sf::Vector2f({1780.f, 350.f}),
        sf::Vector2f({950.f, 540.f}),
        sf::Vector2f({1310.f, 650.f}),
        sf::Vector2f({1650.f, 720.f}),
        sf::Vector2f({160.f, 780.f}),
        sf::Vector2f({520.f, 920.f}),
        sf::Vector2f({1040.f, 860.f}),
        sf::Vector2f({1420.f, 1050.f}),
        sf::Vector2f({1850.f, 1160.f}),
        sf::Vector2f({280.f, 1270.f}),
        sf::Vector2f({710.f, 1400.f}),
        sf::Vector2f({1180.f, 1320.f}),
        sf::Vector2f({1540.f, 1460.f}),
        sf::Vector2f({1900.f, 1510.f}),
        sf::Vector2f({75.f, 250.f}),
        sf::Vector2f({330.f, 620.f}),
        sf::Vector2f({760.f, 310.f}),
        sf::Vector2f({1010.f, 90.f}),
        sf::Vector2f({1360.f, 430.f}),
        sf::Vector2f({1720.f, 590.f}),
        sf::Vector2f({1940.f, 180.f}),
        sf::Vector2f({220.f, 1050.f}),
        sf::Vector2f({460.f, 1160.f}),
        sf::Vector2f({810.f, 730.f}),
        sf::Vector2f({1090.f, 1120.f}),
        sf::Vector2f({1260.f, 920.f}),
        sf::Vector2f({1590.f, 970.f}),
        sf::Vector2f({1810.f, 1360.f}),
        sf::Vector2f({100.f, 1490.f}),
        sf::Vector2f({640.f, 1540.f}),
        sf::Vector2f({970.f, 1450.f}),
        sf::Vector2f({1330.f, 1260.f}),
        sf::Vector2f({1680.f, 1540.f}),
        sf::Vector2f({1960.f, 920.f})};

    // stone sprite making

    sf::Texture stones_sprite_sheet;
    if (!stones_sprite_sheet.loadFromFile("Textures/2 Objects/4 Stone/11.png"))
    {
        std::cout << "ERROR" << std::endl;

        return 4;
    }
    sf::Sprite pebble(stones_sprite_sheet);

    // Load the bull sprite sheet and create the bull from its first frame.

    sf::Texture bull_sprite_sheet;

    if (!bull_sprite_sheet.loadFromFile("Textures/Bull_animation_with_shadow.png"))
    {
        std::cout << "ERROR" << std::endl;

        return 5;
    }

    // Load the texture for chicks
    sf::Texture chick_sprite_sheet;

    if (!chick_sprite_sheet.loadFromFile("Textures/Chick_animation_with_shadow.png"))
    {
        // If the file cannot be loaded, print an error message.
        std::cout << "ERROR" << std::endl;

        // Stop the program because the turkey sprite cannot be drawn without this texture.
        return 6;
    }

    std::array<sf::Sprite, 3> chicks = {
        createSprite(chick_sprite_sheet, {450.f, 110.f}, {1.5, 1.5}, sf::IntRect({0, 0}, chicksize)),
        createSprite(chick_sprite_sheet, {580.f, 130.f}, {1.5, 1.5}, sf::IntRect({0, 0}, chicksize)),
        createSprite(chick_sprite_sheet, {650.f, 170.f}, {1.5, 1.5}, sf::IntRect({0, 0}, chicksize))};

    // Guy House Sprite

    sf::Sprite House(house_sprite_sheet, sf::IntRect({144, 0}, {80, 112}));

    // house position

    House.setPosition({40, 10});
    House.setScale({4.5, 4.5});

    // bull sprite

    sf::Sprite bull(bull_sprite_sheet, sf::IntRect({0, 0}, bullsize));

    // Scale the bull up so it matches the size of the fence pen on screen.
    bull.setScale({3.f, 3.f});

    // Start the bull inside the fenced area before random movement begins.
    bull.setPosition({500.f, 330.f});

    // horizontal fence loading

    sf::Texture horizontal_fence_sprite;

    if (!horizontal_fence_sprite.loadFromFile("Textures/2 Objects/2 Fence/1.png"))
    {
        std::cout << "ERROR" << std::endl;

        return 6;
    }
    sf::Sprite horizontalfence(horizontal_fence_sprite);
    horizontalfence.setScale({2.0f, 2.0f});

    // vertical fence loading

    sf::Texture vertical_fence_sprite;

    if (!vertical_fence_sprite.loadFromFile("Textures/2 Objects/2 Fence/7.png"))
    {
        std::cout << "ERROR" << std::endl;

        return 7;
    }
    sf::Sprite verticalfence(vertical_fence_sprite);
    verticalfence.setScale({2.0f, 2.0f});

    // Create the turkey sprite using the sprite sheet texture.
    // The IntRect chooses only the first 32x32 frame from the full sprite sheet.
    sf::Sprite turkey(turkey_sprite_sheet, sf::IntRect({0, 0}, framesize));

    // Scale the small 32x32 sprite up 4 times so it is easier to see in the window.
    turkey.setScale({1.7f, 1.7f});

    // Place the turkey near the middle-left area of the window at the start.
    turkey.setPosition({260.f, 180.f});

    // This timer counts how much time has passed since the last animation frame change.
    float anim_timer = 0.f;

    // This is the current column number in the sprite sheet animation.
    int animationframe = 0;

    // Row 0 in the sprite sheet shows the turkey facing down.
    int downRow = 0;

    // Row 1 in the sprite sheet shows the turkey facing up.
    int upRow = 1;

    // Row 2 in the sprite sheet shows the turkey facing left.
    int leftRow = 2;

    // Row 3 in the sprite sheet shows the turkey facing right.
    int rightRow = 3;

    // This is the movement speed of the turkey in pixels per second.
    float speed = 150.0f;

    // Stores the bull's current direction so it keeps walking the same way until the timer changes it.
    sf::Vector2f bullmove(1.f, 0.f);

    // Bull sprite sheet

    float bull_anim_timer = 0.f;
    int bull_animation_frame = 0;
    int bulldirectionrow = rightRow;

    // Counts down to the next random direction change for the bull.
    float bulltimer = 0.f;

    // Bull movement speed in pixels per second.
    float bullspeed = 45.f;

    //

    float chickanimtimer = 0.f;
    int chickanimationframe = 0;
    float chickspeed = 35.f;

    // The clock measures the time between frames.
    sf::Clock clock;

    // This stores which row of the sprite sheet should be shown right now.
    int directionrow = 0;

    // Fence rectangle that also defines the bull's allowed movement area.

    float topfenceleft = 410.f;
    float topfencetop = 70.f;
    float topfencewidth = 300.f;
    float topfenceheight = 150.f;

    float fenceleft = 380.f;
    float fencetop = 260.f;
    float fencewidth = 360.f;
    float fenceheight = 300.f;

    // Here is the fence area points

    std::array<sf::FloatRect, 2> fenceAreas = {
        sf::FloatRect({410.f, 70.f}, {300.f, 150.f}), // empty pen
        sf::FloatRect({380.f, 260.f}, {360.f, 300.f}) // bull pen
    };

    // Here is the world boundary rectangle
    sf::FloatRect WorldBounds({0, 0}, {2000, 1600});

    // This list holds the four directions an animal can walk.
    std::array<sf::Vector2f, 4> directions = {

        // Number 0: walk right.
        sf::Vector2f({1.f, 0.f}),

        // Number 1: walk left.
        sf::Vector2f({-1.f, 0.f}),

        // Number 2: walk down.
        sf::Vector2f({0.f, 1.f}),

        // Number 3: walk up.
        sf::Vector2f({0.f, -1.f})};

    // This list says which sprite-sheet row matches each direction above.
    std::array<int, 4> directionRows = {

        // Number 0 matches the right-walking sprites.
        rightRow,

        // Number 1 matches the left-walking sprites.
        leftRow,

        // Number 2 matches the down-walking sprites.
        downRow,

        // Number 3 matches the up-walking sprites.
        upRow};

    std::array<sf::Vector2f, 3> chickmoves = {

        sf::Vector2f(1.f, 0.f),
        sf::Vector2f(-1.f, 0.f),
        sf::Vector2f(0.f, 1.f)};

    std::array<int, 3> chickdirectionrows = {

        rightRow,
        leftRow,
        downRow};

    std::array<float, 3> chicktimers = {

        0.f, 0.5f, 1.f};

    // Keep the game running while the window is open.
    while (window.isOpen())
    {
        // Read all window events, such as closing the window.
        while (const std::optional event = window.pollEvent())
        {
            // Check if the player clicked the close button.
            if (event->is<sf::Event::Closed>())
            {
                // Close the window and end the game loop.
                window.close();
            }
        }

        // This stores how far the turkey should move during this frame.
        sf::Vector2f movement(0.0f, 0.0f);

        // Restart the clock and get the time since the previous frame in seconds.
        float dt = clock.restart().asSeconds();

        bool left = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
        bool up = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);
        bool down = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);
        bool right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
        int pressedkeys = left + up + down + right;

        if (pressedkeys == 1)
        {
            // Check if W is pressed so the turkey moves up.
            if (up)
            {
                // Move up by subtracting from the y position.
                movement.y -= speed * dt;

                // Use the up-facing row from the sprite sheet.
                directionrow = upRow;
            }

            // Check if S is pressed so the turkey moves down.
            else if (down)
            {
                // Move down by adding to the y position.
                movement.y += speed * dt;

                // Use the down-facing row from the sprite sheet.
                directionrow = downRow;
            }

            // Check if A is pressed so the turkey moves left.
            else if (left)
            {
                // Move left by subtracting from the x position.
                movement.x -= speed * dt;

                // Use the left-facing row from the sprite sheet.
                directionrow = leftRow;
            }

            // Check if D is pressed so the turkey moves right.
            else if (right)
            {
                // Move right by adding to the x position.
                movement.x += speed * dt;

                // Use the right-facing row from the sprite sheet.
                directionrow = rightRow;
            }
        }

        // Animate only while the turkey is moving.
        if (movement.x != 0.f || movement.y != 0.f)
        {
            // Add this frame's time to the animation timer.
            anim_timer += dt;

            // Check if enough time has passed to show the next sprite frame.
            if (anim_timer >= animationFrameTime)
            {
                // Reset the timer before counting toward the next frame.
                anim_timer = 0.f;

                // Move to the next animation column, then loop back after frame 5.
                animationframe = (animationframe + 1) % 6;
            }
        }
        else
        {
            // If the turkey is not moving, show the first frame so it looks idle.
            animationframe = 0;

            // Reset the timer so the next movement starts cleanly.
            anim_timer = 0.f;
        }

        // Bull animation (fine for now, but let's work on refactoring later)

        if (bulltimer < 0.f)
        {
            // Choose one of four straight-line directions: right, left, down, or up.
            int direction = std::rand() % 4;
            if (direction == 0)
            {
                bullmove = {1.f, 0.f};
                bulldirectionrow = rightRow;
            }
            if (direction == 1)
            {
                bullmove = {-1.f, 0.f};
                bulldirectionrow = leftRow;
            }
            if (direction == 2)
            {
                bullmove = {0.f, 1.f};
                bulldirectionrow = downRow;
            }
            if (direction == 3)
            {
                bullmove = {0.f, -1.f};
                bulldirectionrow = upRow;
            }
            // Wait 1 to 3 seconds before choosing another random direction.
            bulltimer = 1.f + (std::rand() % 200) / 100.f;
        }

        bool bullmovement = bullmove.x != 0.f || bullmove.y != 0.f;

        if (bullmovement)
        {
            bull_anim_timer += dt;
            if (bull_anim_timer >= animationFrameTime)
            {
                bull_anim_timer = 0.f;
                bull_animation_frame = (bull_animation_frame + 1) % 6;
            }
        }
        else
        {
            bull_animation_frame = 0;
            bull_anim_timer = 0.f;
        }

        sf::Vector2f oldTurkeyPosition = turkey.getPosition();

        // Apply the movement calculated from the keyboard input.
        turkey.move(movement);

        pebble.setPosition({210.f, 360.f});

        sf::FloatRect turkeyRect = turkey.getGlobalBounds();
        sf::FloatRect stoneRect = pebble.getGlobalBounds();

        // The Collision code should go here!
        if (turkeyRect.findIntersection(stoneRect))
        {
            turkey.setPosition(oldTurkeyPosition);
        }

        if (turkeyRect.findIntersection(fenceAreas.at(0)) ||
            turkeyRect.findIntersection(fenceAreas.at(1)))
        {
            turkey.setPosition(oldTurkeyPosition);
        }

        if (!turkeyRect.findIntersection(WorldBounds))
        {
            turkey.setPosition(oldTurkeyPosition);
        }

        // Choose the correct 32x32 rectangle from the sprite sheet.
        // X chooses the animation frame column, and Y chooses the direction row.
        turkey.setTextureRect(sf::IntRect({animationframe * framesize.x, directionrow * framesize.y}, framesize));

        sf::Vector2f TurkeyPosition = turkey.getPosition();

        sf::Vector2f TurkeyScale = turkey.getScale();

        sf::Vector2f TurkeyCenter(TurkeyPosition.x + framesize.x * TurkeyScale.x / 2.0f,
                                  TurkeyPosition.y + framesize.y * TurkeyScale.y / 2.0f);
        Camera.setCenter({std::clamp(TurkeyCenter.x, 400.f, worldwidth - 400.f),
                          std::clamp(TurkeyCenter.y, 300.f, worldheight - 300.f)});
        window.setView(Camera);

        // Farmer movement - The farmer will either randomly move around, or chase the turkey if it moves within close distance to the farmer.

        sf::Vector2f visualDistance = turkey.getPosition() - farmer.getPosition();
        sf::Vector2f minimalChaseDistance = {25.f, 25.f};
        float farmerTurkeyDistance = std::sqrt(
            visualDistance.x * visualDistance.x + visualDistance.y * visualDistance.y);

        if (farmerTurkeyDistance < 210.f)
        {
            farmerTimer -= dt;

            if (farmerTimer < 0.f)
            {
                chaseDirection(farmerMove,
                               farmerDirectionRow,
                               directions,
                               farmerTimer,
                               farmerDirectionRows,
                               visualDistance);
            }
            sf::Vector2f oldFarmerPosition = farmer.getPosition();

            farmer.move({farmerMove.x * farmerSpeed * dt,
                         farmerMove.y * farmerSpeed * dt});

            if (farmer.getGlobalBounds().findIntersection(fenceAreas[0]) ||
                farmer.getGlobalBounds().findIntersection(fenceAreas[1]))
            {
                farmer.setPosition(oldFarmerPosition);
                farmerTimer = 0.f;
            }

            farmerAnimationTimer += dt;

            if (farmerAnimationTimer >= animationFrameTime)
            {
                farmerAnimationTimer = 0.f;
                farmerAnimationFrame = (farmerAnimationFrame + 1) % 6;
            }

            // farmer.setTextureRect(
            //     sf::IntRect(
            //         {farmerAnimationFrame * farmerFrameSize.x,
            //          farmerDirectionRow * farmerFrameSize.y},
            //         farmerFrameSize));
        }
        else
        {
            farmerTimer -= dt;

            if (farmerTimer < 0.f)
            {
                chooseRandomDirection(
                    farmerMove,
                    farmerDirectionRow,
                    farmerTimer,
                    directions,
                    farmerDirectionRows);
            }

            sf::Vector2f oldFarmerPosition = farmer.getPosition();

            farmer.move({farmerMove.x * farmerSpeed * dt,
                         farmerMove.y * farmerSpeed * dt});

            if (farmer.getGlobalBounds().findIntersection(fenceAreas[0]) ||
                farmer.getGlobalBounds().findIntersection(fenceAreas[1]))
            {
                farmer.setPosition(oldFarmerPosition);
                farmerTimer = 0.f;
            }

            farmerAnimationTimer += dt;

            if (farmerAnimationTimer >= animationFrameTime)
            {
                farmerAnimationTimer = 0.f;
                farmerAnimationFrame = (farmerAnimationFrame + 1) % 6;
            }
        }
            sf::Vector2i farmerFramePosition(
                    farmerAnimationFrame * farmerFrameSize.x,
                     farmerDirectionRow * farmerFrameSize.y);
            sf::Vector2i displayedFarmerFrameSize = farmerFrameSize;

        
        if(farmerMove.x < 0.f)
        {
            farmerFramePosition.x += farmerFrameSize.x;
            displayedFarmerFrameSize.x = -farmerFrameSize.x;

        }
        farmer.setTextureRect(sf::IntRect(farmerFramePosition, displayedFarmerFrameSize));

        

        // Clear the window then load grass tiles
        window.clear();
        for (int y = 0; y < worldheight; y += 32)
        {
            for (int x = 0; x < worldwidth; x += 32)
            {
                grass.setPosition({float(x), float(y)});
                window.draw(grass);
            }
        }

        // Draw a few grass decoration sprites on top of the background.
        for (const sf::Vector2f &position : grassPositions)
        {
            smallgrass.setPosition(position);
            window.draw(smallgrass);
        }

        // Draw a few stone decoration sprites on top of the background.

        window.draw(pebble);
        // pebble.setPosition({520.f, 280.f});
        // window.draw(pebble);
        // pebble.setPosition({700.f, 470.f});
        // window.draw(pebble);

        // House draw
        window.draw(House);

        // Farmer draw
        window.draw(farmer);

        // Distance between repeated fence sprites when drawing the pen border.
        float horizontalfencestep = horizontal_fence_sprite.getSize().x * horizontalfence.getScale().x;
        float verticalfencestep = vertical_fence_sprite.getSize().y * verticalfence.getScale().y;
        float horizontalfenceheight = horizontal_fence_sprite.getSize().y * horizontalfence.getScale().y;
        float verticalfencewidth = vertical_fence_sprite.getSize().x * verticalfence.getScale().x;
        // Keeps the animals slightly inside the visible fence instead of touching its inner edge.
        float fencemargin = 12.f;
        // Inner fence bounds used for collision checks.
        float insideleft = fenceleft + verticalfencewidth + fencemargin;
        float insidetop = fencetop + horizontalfenceheight + fencemargin;
        float insideright = fenceleft + fencewidth - fencemargin;
        float insidebottom = fencetop + fenceheight - fencemargin;

        // Inner fence bounds for the chick's pen
        float topInsideLeft = topfenceleft + fencemargin + 20.f;
        float topInsideTop = topfencetop + fencemargin + 20.f;
        float topInsideRight = topfenceleft + topfencewidth - fencemargin;
        float topInsideBottom = topfencetop + topfenceheight - fencemargin;

        chickanimtimer += dt;
        if (chickanimtimer >= animationFrameTime)
        {
            chickanimtimer = 0.f;
            chickanimationframe = (chickanimationframe + 1) % 6;
        }

        for (int i = 0; i < chicks.size(); i++)
        {
            // Count down until this chick chooses a new direction.
            chicktimers[i] -= dt;

            // Pick a new direction when its timer runs out.
            if (chicktimers[i] < 0.f)
            {
                chooseRandomDirection(
                    chickmoves[i],
                    chickdirectionrows[i],
                    chicktimers[i],
                    directions,
                    directionRows);
            }

            // Show the correct walking-animation frame.
            chicks[i].setTextureRect(
                sf::IntRect(
                    {chickanimationframe * chicksize.x,
                     chickdirectionrows[i] * chicksize.y},
                    chicksize));

            // Move this chick in its chosen direction.
            chicks[i].move({chickmoves[i].x * chickspeed * dt,
                            chickmoves[i].y * chickspeed * dt});

            // Get the chick's new position.
            sf::Vector2f chickpos = chicks[i].getPosition();

            // Find the furthest right and bottom positions the chick can use.
            float chickright = topInsideRight - chicksize.x * chicks[i].getScale().x;
            float chickbottom = topInsideBottom - chicksize.y * chicks[i].getScale().y;

            // Check whether the chick reached a fence.
            bool chickhitfence = chickpos.x < topInsideLeft ||
                                 chickpos.x > chickright ||
                                 chickpos.y < topInsideTop ||
                                 chickpos.y > chickbottom;

            // Keep the chick inside its pen.
            chickpos.x = std::clamp(chickpos.x, topInsideLeft, chickright);
            chickpos.y = std::clamp(chickpos.y, topInsideTop, chickbottom);
            chicks[i].setPosition(chickpos);

            // Tell it to pick a new direction next frame after a fence hit.
            if (chickhitfence)
            {
                chicktimers[i] = 0.f;
            }
        }

        // Reduce the bull's direction timer by the time since the last frame.
        bulltimer -= dt;

        // Check whether it is time for the bull to choose a new direction.
        if (bulltimer < 0.f)
        {
            // Choose a direction, animation row, and new timer for the bull.
            chooseRandomDirection(
                bullmove,         // The bull's movement direction.
                bulldirectionrow, // The bull's sprite-sheet row.
                bulltimer,        // The bull's direction timer.
                directions,       // The four possible directions.
                directionRows     // The sprite row for each direction.
            );
        }

        bull.setTextureRect(sf::IntRect({bull_animation_frame * bullsize.x, bulldirectionrow * bullsize.y}, bullsize));

        // Move the bull using frame time so its speed stays stable at different frame rates.
        bull.move({bullmove.x * bullspeed * dt, bullmove.y * bullspeed * dt});

        // Read the new position so collision correction can clamp it back inside the fence.
        sf::Vector2f bullpos = bull.getPosition();

        // Right and bottom limits subtract the scaled bull size so the whole sprite stays inside.
        float bullright = insideright - bullsize.x * bull.getScale().x;
        float bullbottom = insidebottom - bullsize.y * bull.getScale().y;

        // Tracks whether the bull touched the fence this frame.
        bool bullhitfence = false;

        if (bullpos.x < insideleft)
        {
            bullpos.x = insideleft;
            bullhitfence = true;
        }
        if (bullpos.x > bullright)
        {
            bullpos.x = bullright;
            bullhitfence = true;
        }
        if (bullpos.y < insidetop)
        {
            bullpos.y = insidetop;
            bullhitfence = true;
        }
        if (bullpos.y > bullbottom)
        {
            bullpos.y = bullbottom;
            bullhitfence = true;
        }

        // Apply the corrected position after all fence collision checks are finished.
        bull.setPosition(bullpos);

        if (bullhitfence)
        {
            // Force a new direction next frame so the bull does not keep pushing into the fence.
            bulltimer = 0.f;
        }

        auto drawfence = [&](float left, float top, float width, float height)
        {
            for (float x = left; x <= left + width; x += horizontalfencestep)
            {
                horizontalfence.setPosition({x, top});
                window.draw(horizontalfence);

                horizontalfence.setPosition({x, top + height});
                window.draw(horizontalfence);
            }

            for (float y = top; y <= top + height; y += verticalfencestep)
            {
                verticalfence.setPosition({left, y});
                window.draw(verticalfence);

                verticalfence.setPosition({left + width, y});
                window.draw(verticalfence);
            }
        };

        for (const sf::Sprite &chick : chicks)
        {
            window.draw(chick);
        }

        drawfence(topfenceleft, topfencetop, topfencewidth, topfenceheight);
        drawfence(fenceleft, fencetop, fencewidth, fenceheight);

        // Draw the bull after movement and collision correction.
        window.draw(bull);

        // Draw the turkey sprite after choosing its position and sprite sheet frame.
        window.draw(turkey);

        // Show everything that was drawn during this frame.
        window.display();
    }

    // Return 0 to say the program finished normally.
    return 0;
}
