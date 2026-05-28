#pragma once

#include <cmath>
#include <ctime>
#include <iostream>
#include <list>
#include <map>
#include <random>
#include <vector>

using namespace std;

enum ColorIndex {
  RED = 0,
  ORANGE,
  YELLOW,
  BLUE,
  GREEN,
  PINK,
  PURPLE,
  BROWN,
  GREY,
  DARKGREY,
  BLACK,
  WHITE
};

const static pair<vector<bool>, char> I = {
    {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0}, 'I'};
const static pair<vector<bool>, char> J = {{0, 1, 0, 0, 1, 0, 1, 1, 0}, 'J'};
const static pair<vector<bool>, char> L = {{0, 1, 0, 0, 1, 0, 0, 1, 1}, 'L'};
const static pair<vector<bool>, char> S = {{0, 1, 1, 1, 1, 0, 0, 0, 0}, 'S'};
const static pair<vector<bool>, char> Z = {{1, 1, 0, 0, 1, 1, 0, 0, 0}, 'Z'};
const static pair<vector<bool>, char> T = {{1, 1, 1, 0, 1, 0, 0, 0, 0}, 'T'};
const static pair<vector<bool>, char> O = {{1, 1, 1, 1}, 'O'};

const static vector<pair<vector<bool>, char>> possibleShapes = {I, J, L, S,
                                                                Z, T, O};

// Tetromino class with possibility to rotate the tetromino. Each tetromino is
// linked with a shape (vect), a name and color, and box size.

class Tetromino {
public:
  // Constructor
  Tetromino(int shapesIndex) {
    shape_ = possibleShapes[shapesIndex];
    // colors are stored in the same order wanted as the shapes
    colorIndex_ = shapesIndex;
    boxSize_ = sqrt(shape_.first.size());
  }

  // Rotates the block either right or left
  void rotate(bool right);

  // Returns shape ID
  char getShapeID() const { return shape_.second; }

  // Returns the shape of the Tetromino
  vector<bool> getShapeVect() const { return shape_.first; }

  // Returns the box size (ex: I = 16, T = 9, O = 4 ...)
  int getBoxSize() const { return boxSize_; }

  // Returns the color index, which is the same as the index int the
  // "possibleShapes"
  int getColorIndex() const { return colorIndex_; }

  // Deconstructor
  ~Tetromino() = default;

private:
  pair<vector<bool>, char> shape_;
  int colorIndex_;
  int boxSize_;
};
