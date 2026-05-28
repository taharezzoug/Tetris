#pragma once

#include "./TerminalManager.h"
#include "./Tetromino.h"
#include <gtest/gtest.h>

// GameGrid class responsible for the drawing via TerminalManager, and the
// logical implementation of the game (everything that revovles around the
// interractions within the grid). The playing grid is one dimensional.
// Takes a testing flag to decide if drawings should be made or not

class GameGrid {

public:
  // Constructor - Real
  GameGrid(bool testFlag = false)
      : staticGrid_(220, {false, 10}), translatedGrid(200), spawnCoord_(0) {
    fill(begin(grid_), end(grid_), false);
    fill(begin(gridNext_), end(gridNext_), false);
    for (int i = 200; i < 220; i++) {
      staticGrid_[i] = {true, ColorIndex::BLACK};
    }
    if (!testFlag) {
      terminal = new TerminalManager(colors);
      numCols = terminal->numCols();
      numRows = terminal->numRows();
      leftBorderY_ = numCols / 2 - 10;
      rightBorderY_ = numRows / 2 + 10;
      translate();
      drawDecor();
    } else {
      terminal = nullptr;
    }
    spawnCoord_ = 4;
    tetroCoord_ = spawnCoord_;
    testFlag_ = testFlag;
  }

  // Draws everything static in the screen (title, box...)
  void drawDecor() const {
    drawBorder();
    drawTitle();
  }

  // Draws borders of game
  void drawBorder() const;

  // Draws the LeaderBoard
  void drawLeaderBoard(vector<pair<string, int>> top3) const;

  // Draws Title
  void drawTitle() const;

  // Dispaly next Tetromino (displays upcoming one on the side)
  void drawNextTetromino(Tetromino *t) const;

  // Draws statistics
  void drawStatistics(map<char, int> stats, int score, int level) const;

  // Draws the chosen or default commands configuration
  void drawCommands(char right, char left) const;

  // Draws static grid
  void drawStatic() const;

  // Checks if Tetromino reaches the border on the -NEXT- move (right or left)
  // Takes into account the box of the Tetromino and the logical values inside
  // it
  bool borderCollision(bool right) const;

  // Checks if Tetromino fits when falling
  bool bottomCollision() const;

  // Draws tetromino on the grid
  void drawDynamic(Tetromino *t) const;

  // Refreshes the tetromino position on the grid
  void tetrominoSpawn(Tetromino *t);

  // Checks if any lines are full and returns the number of lines, then  calls
  // deleteLine()
  int fullLines();

  // Deletes the line at position (row) i
  void deleteLine(int i);

  // Updates grid by drawing and calling next step
  // Returns true if Tetromino can still fall and false if Tetromino is in place
  bool updateGrid(bool fall, Tetromino *current, Tetromino *next,
                  map<char, int> stats, int score, int level);

  // Rotatates the Tetromino, then rewinds rotation if the rotation overlaps the
  // border and static grid
  void rotationAllowed(Tetromino *t, bool right);

  // Translates playing grid dimensions to field dimension to be used as
  // coordinates
  void translate();

  // Increments or decrements the tetroCoordinates by 1.
  void moveHorizontal(bool right);

  // Checks if a tetromino has spawned at roof level and has become static to
  // signal gameover
  bool roof() const;

  // Gets spawn coordinates
  int getSpawnCoord() { return spawnCoord_; }

  // Returns terminal manager pointer
  TerminalManager *getTerminal() { return terminal; }

  // Hard drops the tetromino to the bottom
  void drop(Tetromino *current);

  // Deconstructor
  ~GameGrid() { delete terminal; }

private:
  bool testFlag_;
  static const int width_ = 10;
  static const int length_ = 20;
  bool grid_[220];
  bool gridNext_[220];
  vector<pair<bool, int>> staticGrid_;
  vector<pair<int, int>> translatedGrid;
  int numCols;
  int numRows;
  int spawnCoord_;
  int tetroCoord_;
  int leftBorderY_;
  int rightBorderY_;
  TerminalManager *terminal;

  FRIEND_TEST(GameGrid, borderCollision);
  FRIEND_TEST(GameGrid, bottomCollision);
  FRIEND_TEST(GameGrid, tetrominoSpawn);
  FRIEND_TEST(GameGrid, fullLines);
  FRIEND_TEST(GameGrid, rotationAllowed);
  FRIEND_TEST(GameGrid, moveHorizontal);
  FRIEND_TEST(GameGrid, roof);
  FRIEND_TEST(GameGrid, drop);
  FRIEND_TEST(Game, updateGameState);

  pair<Color, Color> black = {Color(0, 0, 0), Color(0, 0, 0)};
  pair<Color, Color> brown = {Color(0.588, 0.294, 0.0), Color(0, 0, 0)};
  pair<Color, Color> red = {Color(1.0, 0.0, 0.0), Color(0, 0, 0)};
  pair<Color, Color> orange = {Color(1.0, 0.647, 0.0), Color(0, 0, 0)};
  pair<Color, Color> yellow = {Color(1.0, 1.0, 0.0), Color(0, 0, 0)};
  pair<Color, Color> blue = {Color(0.0, 0.0, 1.0), Color(0, 0, 0)};
  pair<Color, Color> green = {Color(0.0, 1.0, 0.0), Color(0, 0, 0)};
  pair<Color, Color> pink = {Color(1.0, 0.03, 0.5), Color(0, 0, 0)};
  pair<Color, Color> purple = {Color(0.502, 0.0, 0.502), Color(0, 0, 0)};
  pair<Color, Color> grey_light = {Color(0.66, 0.66, 0.66), Color(0, 0, 0)};
  pair<Color, Color> grey_dark = {Color(0.41, 0.41, 0.41), Color(0, 0, 0)};
  pair<Color, Color> white = {Color(1, 1, 1), Color(0, 0, 0)};

  const vector<pair<Color, Color>> colors = {
      red,    orange, yellow,     blue,      green, pink,
      purple, brown,  grey_light, grey_dark, black, white};
};