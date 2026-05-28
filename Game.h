#pragma once

#include "./GameGrid.h"
#include "./Tetromino.h"

// Game class responsible for stats and game-state, generates a game grid and
// creates the current Tetromino and next Tetromino. Updates speed, score, and
// level. It has a testFlag in case we don't want to work with the graphical
// part of the game (ex:testing)

static vector<pair<string, int>> top3;

class Game {
public:
  // Constructor
  Game(bool testFlag = false, int level = 0, char r = 's', char l = 'a')
      : startingLevel_(level), rotLeft_(l), rotRight_(r) {
    srand((unsigned)time(0));
    level_ = startingLevel_;
    deletedLines_ = 0;
    score_ = 0;
    grid_ = new GameGrid(testFlag);
    if (!testFlag) {
      grid_->drawCommands(rotRight_, rotLeft_);
      grid_->drawLeaderBoard(top3);
    }
    randomTetromino();
    testFlag_ = testFlag;
  }

  // Generates random current and next Tetrmino
  // Makes sure that the Tetromino's random generation isn't same as previous
  // Increments the the statistics of next Tetromino encounter by 1
  void randomTetromino();

  // Updates level_, score_ and current/next Tetromino
  // Takes a fall parameter, if true then makes the tetromino fall
  // (linked to main.cpp and to the speed)
  void updateGameState(bool fall);

  // Processes key input and calls updateState
  bool processKey();

  // Returns true if game is over
  bool isGameOver() const;

  // Deconstructor
  ~Game() {
    delete grid_;
    delete currentTet_;
    delete nextTet_;
  }

  // Returns speed depending on the speed map of Tetris (from website)
  int getGameSpeed() const {
    return (level_ >= 29 ? 1 : speedTable_.at(level_));
  }

  // Returns the current and next Tetromino
  Tetromino *getCurrentTet() const { return currentTet_; }
  Tetromino *getNextTet() const { return nextTet_; }

  // Returns the Tetromino-encounter statistics
  map<char, int> getStatistics() { return stats_; }

  // Returns score
  int getScore() const { return score_; }

private:
  GameGrid *grid_;
  bool testFlag_;
  int level_;
  // Parsed starting level
  const int startingLevel_;
  int deletedLines_;
  int score_;
  const char rotLeft_;
  const char rotRight_;
  Tetromino *currentTet_ = nullptr;
  Tetromino *nextTet_ = nullptr;
  map<char, int> stats_ = {{'S', 0}, {'Z', 0}, {'J', 0}, {'L', 0},
                           {'O', 0}, {'I', 0}, {'T', 0}};
  // Speed table matching level
  const map<int, int> speedTable_ = {
      {0, 48}, {1, 43}, {2, 38}, {3, 33}, {4, 28}, {5, 23}, {6, 18}, {7, 13},
      {8, 8},  {9, 6},  {10, 5}, {11, 5}, {12, 5}, {13, 4}, {14, 4}, {15, 4},
      {16, 3}, {17, 3}, {18, 3}, {19, 2}, {20, 2}, {21, 2}, {22, 2}, {23, 2},
      {24, 2}, {25, 2}, {26, 2}, {27, 2}, {28, 2}, {29, 1}};

  FRIEND_TEST(Game, randomTetromino);
  FRIEND_TEST(Game, updateGameState);
};
