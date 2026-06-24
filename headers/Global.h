#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp> 
#include <string>
#include <cstring>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <iostream>
#include <fstream>

using namespace std;

// Screen dimensions
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;

// Simple AABB collision detection helper
bool checkCollision(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2);