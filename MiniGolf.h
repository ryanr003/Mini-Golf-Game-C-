#ifndef MINIGOLF_H
#define MINIGOLF_H

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <limits> 

// Game constants
const int SCREEN_WIDTH = 70;
const int SCREEN_HEIGHT = 20;
const double FRICTION = 0.95;
const double POWER_FACTOR = 0.5;
const int MAX_POWER = 10;
const int MAX_STROKES = 8;
const char BALL = 'O';
const char WALL = '#';
const char EMPTY = ' ';
const char HOLE = 'H';
const char WATER = '~';
const char SAND = '.';
const char ROUGH = ':';

// Structure to represent a 2D point with double precision
struct Point {
    double x;
    double y;
    
    Point(double x = 0.0, double y = 0.0) : x(x), y(y) {}
    
    double distance(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

// Structure to represent the ball
struct Ball {
    Point position;
    double velocityX;
    double velocityY;
    bool inHole;
    bool inWater;
    
    Ball() : velocityX(0.0), velocityY(0.0), inHole(false), inWater(false) {}
    
    void reset(const Point& pos) {
        position = pos;
        velocityX = 0.0;
        velocityY = 0.0;
        inHole = false;
        inWater = false;
    }
    
    bool isMoving() const {
        return std::abs(velocityX) > 0.01 || std::abs(velocityY) > 0.01;
    }
    
    void update() {
        position.x += velocityX;
        position.y += velocityY;
        
        // Apply friction
        velocityX *= FRICTION;
        velocityY *= FRICTION;
        
        // Stop very small movements
        if (std::abs(velocityX) < 0.01) velocityX = 0;
        if (std::abs(velocityY) < 0.01) velocityY = 0;
    }
};

// Structure to represent a course
struct Course {
    std::vector<std::string> layout;
    Point startPosition;
    Point holePosition;
    int par;
    std::string name;
    
    Course(const std::vector<std::string>& l, const Point& start, const Point& hole, 
           int p, const std::string& n)
        : layout(l), startPosition(start), holePosition(hole), par(p), name(n) {}
};

// The main game class
class MiniGolf {
private:
    std::vector<Course> courses;
    int currentCourse;
    Ball ball;
    int strokes;
    int totalScore;
    bool gameOver;
    bool quit;
    
    // Private methods
    void initializeCourses();
    void drawCourse();
    void drawPowerBar(int power, char direction);
    void handleCollision();
    char getTerrainAt(int x, int y);
    void clearScreen();
    void showHelp();
    void showGameOver();
    void resetCourse();
    double getTerrainFactor(char terrain);

public:
    MiniGolf();
    void run();
    void processInput();
    void update();
    void render();
    bool shouldQuit() const { return quit; }
    bool isGameOver() const { return gameOver; }
    void stroke(double power, double angleRad);
};

#endif 