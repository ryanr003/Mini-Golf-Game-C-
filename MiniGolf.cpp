#include "MiniGolf.h"
#include <cmath> 

MiniGolf::MiniGolf() : currentCourse(0), strokes(0), totalScore(0), gameOver(false), quit(false) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    
    #ifndef M_PI
    #define M_PI 3.14159265358979323846
    #endif
    
    initializeCourses();
    resetCourse();
}

void MiniGolf::initializeCourses() {
    // Course 1: Simple straight path
    std::vector<std::string> layout1 = {
        "######################################################################",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "######################################################################"
    };
    courses.emplace_back(layout1, Point(7, 5), Point(55, 5), 2, "Straight Shooter");

    // Course 2: With obstacles
    std::vector<std::string> layout2 = {
        "######################################################################",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#            ##########                                              #",
        "#                                                                    #",
        "#                                    ##########                      #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "######################################################################"
    };
    courses.emplace_back(layout2, Point(7, 2), Point(55, 8), 3, "Obstacle Course");

    // Course 3: With water hazards
    std::vector<std::string> layout3 = {
        "######################################################################",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#                  ~~~~~~~~~~~~~~                                    #",
        "#                                                                    #",
        "#                  ~~~~~~~~~~~~~~                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "######################################################################"
    };
    courses.emplace_back(layout3, Point(7, 3), Point(42, 5), 3, "Water Hazard");

    // Course 4: With sand traps
    std::vector<std::string> layout4 = {
        "######################################################################",
        "#                                                                    #",
        "#                                                                    #",
        "#                .........                       .........           #",
        "#                .........                       .........           #",
        "#                .........                       .........           #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "#                                                                    #",
        "######################################################################"
    };
    courses.emplace_back(layout4, Point(7, 3), Point(60, 7), 4, "Sand Trap");

    // Course 5: With rough and complex layout
    std::vector<std::string> layout5 = {
        "######################################################################",
        "#::::::::                                              :::::::::::::#",
        "#::::::::                                              :::::::::::::#",
        "#                              ########                              #",
        "#                             #      #                              #",
        "#            ...              #      #               ...            #",
        "#           .....             #      #              .....           #",
        "#            ...              ########               ...            #",
        "#                                                                   #",
        "#::::::::                                              :::::::::::::#",
        "######################################################################"
    };
    courses.emplace_back(layout5, Point(10, 3), Point(45, 5), 5, "Pro Challenge");
}

void MiniGolf::resetCourse() {
    const Course& course = courses[currentCourse];
    ball.reset(course.startPosition);
    strokes = 0;
}

void MiniGolf::run() {
    while (!quit && !gameOver) {
        render();  
        update();  
        if (!gameOver && !quit && !ball.inHole) { 
            processInput();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void MiniGolf::processInput() {
    if (ball.isMoving()) return; 
    
    if (ball.inHole) {
        return;
    }
    
    if (ball.inWater) {
        strokes++; 
        ball.reset(courses[currentCourse].startPosition);
        clearScreen();
        std::cout << "\nBall went into water! +1 stroke penalty." << std::endl;
        std::cout << "Press Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
        return;
    }

    // Check if maximum strokes reached before allowing another shot
    if (strokes >= MAX_STROKES) {
        totalScore += MAX_STROKES - courses[currentCourse].par;
        clearScreen();
        std::cout << "\nYou've reached the maximum strokes for this course!" << std::endl;
        std::cout << "Moving to next course with a score of +" 
                  << (MAX_STROKES - courses[currentCourse].par) << std::endl;
        std::cout << "Press Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
        
        // Move to next course or end game
        currentCourse++;
        if (currentCourse >= courses.size()) {
            gameOver = true;
            showGameOver();
        } else {
            resetCourse();
        }
        return;
    }

    char input;
    int power = 1;
    char directionX = '0';
    char directionY = '0';

    clearScreen();
    drawCourse();
    
    // Get horizontal direction
    std::cout << "\nSet horizontal direction (a=left, d=right, 0=none, q=quit, h=help): ";
    std::cin >> directionX;
    
    if (directionX == 'q') {
        quit = true;
        return;
    } else if (directionX == 'h') {
        showHelp();
        return;
    }
    
    // Get vertical direction
    if (directionX != 'q' && directionX != 'h') {
        std::cout << "Set vertical direction (w=up, s=down, 0=none): ";
        std::cin >> directionY;
    }
    
    // Validate directions
    bool validDirection = false;
    
    if ((directionX == 'a' || directionX == 'd' || directionX == '0') &&
        (directionY == 'w' || directionY == 's' || directionY == '0')) {
        if (!(directionX == '0' && directionY == '0')) {
            validDirection = true;
        }
    }
    
    if (!validDirection) {
        std::cout << "\nInvalid direction. Try again." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        return;
    }
    
    std::cout << "\nSet power (1-" << MAX_POWER << "): ";
    std::cin >> power;
    
    if (power < 1 || power > MAX_POWER) {
        std::cout << "\nInvalid power. Using power of 5." << std::endl;
        power = 5;
    }
    
    // Calculate angle from direction inputs
    double angle = 0;
    
    if (directionX == '0') {
        // Purely vertical
        if (directionY == 'w') angle = -M_PI / 2;      // Up
        else if (directionY == 's') angle = M_PI / 2;  // Down
    } 
    else if (directionY == '0') {
        // Purely horizontal
        if (directionX == 'a') angle = M_PI;          // Left
        else if (directionX == 'd') angle = 0;        // Right
    } 
    else {
        // Diagonal
        if (directionX == 'a' && directionY == 'w') angle = -3 * M_PI / 4;      // Up-Left
        else if (directionX == 'd' && directionY == 'w') angle = -M_PI / 4;     // Up-Right
        else if (directionX == 'a' && directionY == 's') angle = 3 * M_PI / 4;  // Down-Left
        else if (directionX == 'd' && directionY == 's') angle = M_PI / 4;      // Down-Right
    }
    
    stroke(power, angle);
}

void MiniGolf::stroke(double power, double angleRad) {
    strokes++;
    
    // Set velocity based on power and angle
    ball.velocityX = std::cos(angleRad) * power * POWER_FACTOR;
    ball.velocityY = std::sin(angleRad) * power * POWER_FACTOR;
}

void MiniGolf::update() {
    // First check if ball is in hole from a previous update
    if (ball.inHole) {
        int courseScore = strokes - courses[currentCourse].par;
        totalScore += courseScore;
        
        // Display course completion message
        clearScreen();
        std::cout << "\nCourse " << (currentCourse + 1) << " completed in " << strokes << " strokes!" << std::endl;
        std::cout << "Par " << courses[currentCourse].par;
        
        if (courseScore < 0) std::cout << " (" << courseScore << ")";
        else if (courseScore > 0) std::cout << " (+" << courseScore << ")";
        else std::cout << " (even)";
        
        std::cout << "\nTotal score: ";
        if (totalScore < 0) std::cout << totalScore;
        else if (totalScore > 0) std::cout << "+" << totalScore;
        else std::cout << "Even";
        
        std::cout << "\n\nPress Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
        
        // Move to next course or end game
        currentCourse++;
        if (currentCourse >= courses.size()) {
            gameOver = true;
            showGameOver();
        } else {
            resetCourse();
        }
        
        ball.inHole = false;
        return;
    }
    
    if (ball.inWater) {
        return;
    }

    if (ball.isMoving()) {
        ball.update();
        
        // Check terrain effects
        char terrain = getTerrainAt(ball.position.x, ball.position.y);
        double terrainFactor = getTerrainFactor(terrain);
        
        ball.velocityX *= terrainFactor;
        ball.velocityY *= terrainFactor;
        
        if (terrain == WATER) {
            ball.inWater = true;
            ball.velocityX = 0;
            ball.velocityY = 0;
            return;
        }
        
        handleCollision();
    }
    
    // Check if ball is in hole or close enough (within 1.5 units)
    double distance = ball.position.distance(courses[currentCourse].holePosition);
    
    if (distance <= 1.5 && !ball.inHole) {
        ball.inHole = true;
        ball.velocityX = 0;
        ball.velocityY = 0;
        return;
    }
}

double MiniGolf::getTerrainFactor(char terrain) {
    switch (terrain) {
        case SAND: return 0.7;  // Ball slows down in sand
        case ROUGH: return 0.8; // Ball slows down in rough but not as much as sand
        case WATER: return 0.0; // Ball stops in water
        default: return 1.0;    // Normal terrain has no effect
    }
}

void MiniGolf::handleCollision() {
    const Course& course = courses[currentCourse];
    
    // Get the current position
    int x = static_cast<int>(ball.position.x);
    int y = static_cast<int>(ball.position.y);
    
    // Check horizontal collisions
    if (getTerrainAt(x + (ball.velocityX > 0 ? 1 : -1), y) == WALL) {
        ball.velocityX = -ball.velocityX * 0.5; // Bounce with energy loss
    }
    
    // Check vertical collisions
    if (getTerrainAt(x, y + (ball.velocityY > 0 ? 1 : -1)) == WALL) {
        ball.velocityY = -ball.velocityY * 0.5; // Bounce with energy loss
    }
}

char MiniGolf::getTerrainAt(int x, int y) {
    const Course& course = courses[currentCourse];
    
    if (y < 0 || y >= course.layout.size() || 
        x < 0 || x >= course.layout[y].size()) {
        return WALL;
    }
    return course.layout[y][x];
}

void MiniGolf::render() {
    if (gameOver || quit) return;
    
    clearScreen();
    drawCourse();
    
    // Display course info and stroke count
    std::cout << "\nCourse " << (currentCourse + 1) << ": " << courses[currentCourse].name 
              << " (Par " << courses[currentCourse].par << ")" << std::endl;
    std::cout << "Strokes: " << strokes << "/" << MAX_STROKES << std::endl;
    std::cout << "Total score: ";
    if (totalScore < 0) std::cout << totalScore;
    else if (totalScore > 0) std::cout << "+" << totalScore;
    else std::cout << "Even";
    std::cout << std::endl;
    
    double distance = ball.position.distance(courses[currentCourse].holePosition);
    std::cout << "Distance to hole: " << distance << " units" << std::endl;
        
    if (ball.isMoving()) {
        std::cout << "\nBall is moving..." << std::endl;
    } else if (!ball.inHole && !ball.inWater) {
        std::cout << "\nPress any key to take your shot..." << std::endl;
    }
}

void MiniGolf::drawCourse() {
    const Course& course = courses[currentCourse];
    
    std::vector<std::string> display = course.layout;
    
    int holeX = static_cast<int>(course.holePosition.x);
    int holeY = static_cast<int>(course.holePosition.y);
    
    if (holeY >= 0 && holeY < display.size() && 
        holeX >= 0 && holeX < display[holeY].size()) {
        display[holeY][holeX] = HOLE;
    }
    
    // Add ball
    if (!ball.inHole) {
        int ballX = static_cast<int>(ball.position.x);
        int ballY = static_cast<int>(ball.position.y);
        
        if (ballY >= 0 && ballY < display.size() && 
            ballX >= 0 && ballX < display[ballY].size()) {
            
            if (ballX == holeX && ballY == holeY) {
                display[ballY][ballX] = BALL;
            } else {
                display[ballY][ballX] = BALL;
            }
        }
    }
    
    // Print the course
    for (const std::string& row : display) {
        std::cout << row << std::endl;
    }
}

void MiniGolf::drawPowerBar(int power, char direction) {
    std::cout << "Direction: ";
    switch (direction) {
        case 'w': std::cout << "Up"; break;
        case 's': std::cout << "Down"; break;
        case 'a': std::cout << "Left"; break;
        case 'd': std::cout << "Right"; break;
        default: std::cout << "None";
    }
    
    std::cout << " | Power: [";
    for (int i = 1; i <= MAX_POWER; i++) {
        std::cout << (i <= power ? "=" : " ");
    }
    std::cout << "] " << power << "/" << MAX_POWER << std::endl;
}

void MiniGolf::clearScreen() {
    // For Windows
    #ifdef _WIN32
    std::system("cls");
    // For Unix/Linux/MacOS
    #else
    std::system("clear");
    #endif
}

void MiniGolf::showHelp() {
    clearScreen();
    std::cout << "=== Mini Golf Help ===" << std::endl;
    std::cout << "O - Your ball" << std::endl;
    std::cout << "H - Hole" << std::endl;
    std::cout << "# - Wall" << std::endl;
    std::cout << "~ - Water hazard" << std::endl;
    std::cout << ". - Sand trap (slows ball)" << std::endl;
    std::cout << ": - Rough (slightly slows ball)" << std::endl;
    std::cout << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "w - Aim up" << std::endl;
    std::cout << "s - Aim down" << std::endl;
    std::cout << "a - Aim left" << std::endl;
    std::cout << "d - Aim right" << std::endl;
    std::cout << "1-" << MAX_POWER << " - Set power" << std::endl;
    std::cout << "h - Show this help" << std::endl;
    std::cout << "q - Quit game" << std::endl;
    std::cout << std::endl;
    std::cout << "Rules:" << std::endl;
    std::cout << "- Get the ball in the hole in as few strokes as possible" << std::endl;
    std::cout << "- Each course has a par score to aim for" << std::endl;
    std::cout << "- Maximum " << MAX_STROKES << " strokes per course" << std::endl;
    std::cout << "- Water hazards add a penalty stroke and reset ball position" << std::endl;
    std::cout << "- Ball within 1.5 units of the hole counts as in" << std::endl;
    std::cout << std::endl;
    std::cout << "Press Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void MiniGolf::showGameOver() {
    clearScreen();
    std::cout << "===================================" << std::endl;
    std::cout << "           GAME OVER!" << std::endl;
    std::cout << "===================================" << std::endl;
    std::cout << "You've completed all " << courses.size() << " courses!" << std::endl;
    std::cout << "Final score: ";
    
    if (totalScore < 0) std::cout << totalScore << " (Under par)";
    else if (totalScore > 0) std::cout << "+" << totalScore << " (Over par)";
    else std::cout << "Even par";

    std::cout << std::endl << std::endl;
    
    // Display a rating based on score
    if (totalScore < -5) 
        std::cout << "Rating: PGA Tour Pro!" << std::endl;
    else if (totalScore < 0) 
        std::cout << "Rating: Golf Champion!" << std::endl;
    else if (totalScore == 0) 
        std::cout << "Rating: Par for the Course!" << std::endl;
    else if (totalScore < 5) 
        std::cout << "Rating: Weekend Golfer" << std::endl;
    else 
        std::cout << "Rating: Beginner (Keep practicing!)" << std::endl;
    
    std::cout << std::endl;
    std::cout << "Thanks for playing Mini Golf!" << std::endl;
    std::cout << "===================================" << std::endl;
}