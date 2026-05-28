#include "./Game.h"

//____________________________________________________________________________
void Game::randomTetromino() {
  // i is between 1 and 7. Use i=1 to test purposes (generating only I shape)
  int i = 7;
  int nextID = rand() % i;
  // starting situation, creation of Tetrominos
  if (currentTet_ == nullptr && nextTet_ == nullptr) {
    int currentIndex = rand() % i;
    currentTet_ = new Tetromino(currentIndex);
    // check to avoid duplicat
    if (nextID == currentIndex) {
      nextID = rand() % i;
    }
    nextTet_ = new Tetromino(nextID);
    stats_[currentTet_->getShapeID()]++;
    stats_[nextTet_->getShapeID()]++;
  } else {
    delete currentTet_;
    currentTet_ = nextTet_;
    nextTet_ = new Tetromino(nextID);
    // check to avoid duplicat
    if (nextTet_->getShapeID() == currentTet_->getShapeID()) {
      delete nextTet_;
      nextTet_ = new Tetromino(rand() % i);
    }
    stats_[nextTet_->getShapeID()]++;
  }
}

//____________________________________________________________________________
void Game::updateGameState(bool fall) {
  int lines = grid_->fullLines();
  if (lines != 0) {
    deletedLines_ += lines;
    switch (lines) {
    case 1:
      score_ += 40 * (level_ + 1);
      break;
    case 2:
      score_ += 100 * (level_ + 1);
      break;
    case 3:
      score_ += 300 * (level_ + 1);
      break;
    default:
      score_ += 1200 * (level_ + 1);
      break;
    }
    level_ = startingLevel_ + (int)deletedLines_ / 10;
  }

  // grid sends back response to see if new tet is needed to generate
  if (!testFlag_ &&
      !grid_->updateGrid(fall, currentTet_, nextTet_, stats_, score_, level_)) {
    randomTetromino();
  }
}

//____________________________________________________________________________
// check for top/roof/ceil mark to end game
bool Game::isGameOver() const { return grid_->roof(); }

//____________________________________________________________________________
bool Game::processKey() {
  bool returnval = false;
  UserInput key = grid_->getTerminal()->getUserInput();
  // switch case not possible because rotLeft and rotRight are not const at
  // compiling time
  if (key.keycode_ == rotLeft_) {
    grid_->rotationAllowed(currentTet_, false);
  } else if (key.keycode_ == rotRight_) {
    grid_->rotationAllowed(currentTet_, true);
  } else if (key.keycode_ == 32) { // hard drop + extra point!
    grid_->drop(currentTet_);
    score_ += (level_ * level_);
    returnval = true;
  } else if (key.isKeyLeft()) {
    if (!grid_->borderCollision(false)) {
      grid_->moveHorizontal(true);
    }
  } else if (key.isKeyRight()) {
    if (!grid_->borderCollision(true)) {
      grid_->moveHorizontal(false);
    }
  } else if (key.isKeyDown()) { // soft drop
    returnval = true;
  }
  grid_->tetrominoSpawn(currentTet_);
  grid_->drawDynamic(currentTet_);
  return returnval;
};