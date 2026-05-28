#include "./GameGrid.h"

//____________________________________________________________________________
bool GameGrid::borderCollision(bool right) const {
  if (!right) { // check left collision
    for (int i = 0; i < 200; i++) {
      if ((grid_[i + 1] && staticGrid_[i].first) || (i % 10 == 0 && grid_[i])) {
        return true;
      }
    }
  } else { // check right collision
    for (int i = 0; i < 200; i++) {
      if ((grid_[i] && staticGrid_[i + 1].first) || (i % 10 == 9 && grid_[i])) {
        return true;
      }
    }
  }
  return false;
}

//____________________________________________________________________________
void GameGrid::drawBorder() const {
  int middleCol = numCols / 2; //

  for (int i = 0; i < 12; i++) {
    terminal->drawPixel(6, middleCol - 5 + i, i % 2 + 8);
    terminal->drawPixel(27, middleCol - 5 + i, (i + 1) % 2 + 8);
  }
  for (int i = 0; i < 22; i++) {
    terminal->drawPixel(6 + i, middleCol - 5, i % 2 + 8);
    terminal->drawPixel(6 + i, middleCol + 6, (i + 1) % 2 + 8);
  }

  terminal->refresh();
}

//____________________________________________________________________________
void GameGrid::drawTitle() const {
  int middleCol = numCols / 2;
  int i = YELLOW;
  terminal->drawPixel(6, middleCol - 19, i);
  terminal->drawPixel(7, middleCol - 19, i);
  terminal->drawPixel(8, middleCol - 19, i);
  terminal->drawPixel(9, middleCol - 19, i);
  terminal->drawPixel(10, middleCol - 19, i);
  terminal->drawPixel(7, middleCol - 18, i);
  i = ORANGE;
  terminal->drawPixel(6, middleCol - 17, i);
  terminal->drawPixel(7, middleCol - 17, i);
  terminal->drawPixel(8, middleCol - 17, i);
  terminal->drawPixel(9, middleCol - 17, i);
  terminal->drawPixel(10, middleCol - 17, i);
  terminal->drawPixel(6, middleCol - 16, i);
  terminal->drawPixel(8, middleCol - 16, i);
  terminal->drawPixel(10, middleCol - 16, i);

  i = RED;
  terminal->drawPixel(6, middleCol - 15, i);
  terminal->drawPixel(7, middleCol - 15, i);
  terminal->drawPixel(8, middleCol - 15, i);
  terminal->drawPixel(9, middleCol - 15, i);
  terminal->drawPixel(10, middleCol - 15, i);
  terminal->drawPixel(7, middleCol - 14, i);

  i = BLUE;
  terminal->drawPixel(6, middleCol - 13, i);
  terminal->drawPixel(7, middleCol - 13, i);
  terminal->drawPixel(8, middleCol - 13, i);
  terminal->drawPixel(9, middleCol - 13, i);
  terminal->drawPixel(10, middleCol - 13, i);
  terminal->drawPixel(6, middleCol - 12, i);
  terminal->drawPixel(6, middleCol - 11, i);
  terminal->drawPixel(7, middleCol - 12, i);
  terminal->drawPixel(7, middleCol - 11, i);
  terminal->drawPixel(9, middleCol - 12, i);
  terminal->drawPixel(10, middleCol - 11, i);

  i = GREEN;

  terminal->drawPixel(6, middleCol - 10, i);
  terminal->drawPixel(7, middleCol - 10, i);
  terminal->drawPixel(8, middleCol - 10, i);
  terminal->drawPixel(9, middleCol - 10, i);
  terminal->drawPixel(10, middleCol - 10, i);

  i = PURPLE;
  terminal->drawPixel(6, middleCol - 9, i);
  terminal->drawPixel(7, middleCol - 9, i);
  terminal->drawPixel(8, middleCol - 9, i);
  terminal->drawPixel(10, middleCol - 9, i);
  terminal->drawPixel(6, middleCol - 8, i);
  terminal->drawPixel(8, middleCol - 8, i);
  terminal->drawPixel(9, middleCol - 8, i);
  terminal->drawPixel(10, middleCol - 8, i);
  string taha = " By Taha";
  terminal->drawString(11, middleCol - 11, PINK, taha.c_str());
}

//____________________________________________________________________________
void GameGrid::drawCommands(char right, char left) const {
  int middleCol = numCols / 2;

  const char *header = "----Key Commands----";
  char leftRotation[20];
  char rightRotation[20];
  const char *move = "Move: LEFT/RIGHT";
  const char *descend = "Descend: DOWN";
  const char *hardDrop = "Hard Drop: SPACE";

  snprintf(leftRotation, sizeof(leftRotation), "Left rotation: %c", left);
  snprintf(rightRotation, sizeof(rightRotation), "Right rotation: %c", right);

  terminal->drawString(15, middleCol - 19, GREY, header);
  terminal->drawString(16, middleCol - 19, DARKGREY, leftRotation);
  terminal->drawString(17, middleCol - 19, DARKGREY, rightRotation);
  terminal->drawString(18, middleCol - 19, DARKGREY, move);
  terminal->drawString(19, middleCol - 19, DARKGREY, descend);
  terminal->drawString(20, middleCol - 19, DARKGREY, hardDrop);

  terminal->refresh();
}

//____________________________________________________________________________
void GameGrid::drawDynamic(Tetromino *t) const {
  int color = t->getColorIndex();
  for (int i = 0; i < 200; i++) {
    if (grid_[i]) {
      terminal->drawPixel(translatedGrid[i].second, translatedGrid[i].first,
                          color);
    } else {
      terminal->drawPixel(translatedGrid[i].second, translatedGrid[i].first,
                          staticGrid_[i].second);
    }
  }
  terminal->refresh();
}

//____________________________________________________________________________
void GameGrid::drawStatic() const {
  for (int i = 0; i < 200; i++) {
    terminal->drawPixel(translatedGrid[i].second, translatedGrid[i].first,
                        staticGrid_[i].second);
  }
  terminal->refresh();
}

//____________________________________________________________________________
void GameGrid::tetrominoSpawn(Tetromino *t) {
  fill(begin(grid_), end(grid_), false);
  int size = t->getBoxSize();
  vector<bool> shape = t->getShapeVect();
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      grid_[width_ * i + j + tetroCoord_] = shape[i * size + j];
    }
  }
}

//____________________________________________________________________________
void GameGrid::moveHorizontal(bool right) {
  if (right) {
    fill(begin(grid_), end(grid_), false);
    tetroCoord_ -= 1;
  } else {
    fill(begin(grid_), end(grid_), false);
    tetroCoord_ += 1;
  }
}

//____________________________________________________________________________
bool GameGrid::updateGrid(bool fall, Tetromino *current, Tetromino *next,
                          map<char, int> stats, int score, int level) {

  GameGrid::drawStatistics(stats, score, level);
  GameGrid::tetrominoSpawn(current);
  GameGrid::drawDynamic(current);
  GameGrid::drawNextTetromino(next);

  // if the tetromino can fall further, update its position
  if (fall && !bottomCollision()) {
    tetroCoord_ = tetroCoord_ + 10;
    terminal->refresh();
    return true;
  } else { // returns to generate a new tetromino
    for (int i = 0; i < 200; i++) {
      if (grid_[i]) {
        staticGrid_[i] = {true, current->getColorIndex()};
      }
    }
    tetroCoord_ = spawnCoord_;
    fill(begin(grid_), end(grid_), false);
    terminal->refresh();
    return false;
  }
}

//____________________________________________________________________________
void GameGrid::translate() {
  int startCol = numCols / 2 - 4;
  int startRow = 7;
  int x = 0;
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 10; j++) {
      translatedGrid[x].first = (startCol + j) % (startCol + 10);
      translatedGrid[x].second = (startRow + i) % 27;
      x++;
    }
  }
}

//____________________________________________________________________________
bool GameGrid::bottomCollision() const {
  for (int i = 0; i < 200; i++) {
    if (grid_[i] && staticGrid_[i + 10].first) {
      return true;
    }
  }
  return false;
}

//____________________________________________________________________________
void GameGrid::rotationAllowed(Tetromino *t, bool right) {
  bool temp[220];
  for (int i = 0; i < 220; i++) {
    temp[i] = grid_[i];
  }

  // simulation on temporary grid to see if overlap
  t->rotate(right);
  GameGrid::tetrominoSpawn(t);
  for (int i = 0; i < 200; i++) {
    if ((grid_[i] && staticGrid_[i].first) || borderCollision(right)) {
      for (int j = 0; j < 220; j++) {
        grid_[j] = temp[j];
      }
      t->rotate(!right); // reverts rotation if it overlaps
      break;
    }
  }
  GameGrid::tetrominoSpawn(t);
}

//____________________________________________________________________________
int GameGrid::fullLines() {
  int x = 0;
  for (int i = 0; i < 20; i++) {
    bool fullLine = true;
    for (int j = 0; j < 10; j++) {
      if (!staticGrid_[i * 10 + j].first) {
        fullLine = false;
        break;
      }
    }

    if (fullLine) {
      x += 1;
      for (int x = 0; x < 10; x++) {
        staticGrid_[i * 10 + x].second = WHITE;
      }

      if (!testFlag_) {
        GameGrid::drawStatic();
      }
      usleep(50'000);
      deleteLine(i);
    }
  }
  return x;
}

//____________________________________________________________________________
void GameGrid::deleteLine(int row) {
  for (int j = 0; j < 10; ++j) {
    for (int i = row; i > 0; --i) {
      staticGrid_[i * 10 + j] = staticGrid_[(i - 1) * 10 + j];
    }
    staticGrid_[j] = {false, BLACK};
  }
}

//____________________________________________________________________________
bool GameGrid::roof() const {
  if (staticGrid_[14].first || staticGrid_[15].first || staticGrid_[16].first) {
    return true;
  }
  return false;
}

//____________________________________________________________________________
void GameGrid::drawNextTetromino(Tetromino *t) const {
  int boxCol = numCols / 2 + 10;
  int boxRow = numRows / 2;
  int boxSize = t->getBoxSize();
  string upcoming = "Upcoming...";
  terminal->drawString(boxRow - 2, boxCol - 1, t->getColorIndex(),
                       upcoming.c_str());
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      terminal->drawPixel(boxRow + i, boxCol + j, BLACK);
    }
  }
  for (int i = 0; i < boxSize; i++) {
    for (int j = 0; j < boxSize; j++) {
      if (t->getShapeVect()[i * boxSize + j])
        terminal->drawPixel(boxRow + i, boxCol + j, t->getColorIndex());
    }
  }
  terminal->refresh();
}

//____________________________________________________________________________
void GameGrid::drawStatistics(map<char, int> stats, int score,
                              int level) const {
  int boxCol = numCols / 2 + 10;
  int boxRow = numRows / 2 - 10;
  char buffer[2];
  int col = 0;
  for (int i = 0; i < 7; i++) {
    buffer[0] = possibleShapes[i].second;
    buffer[1] = '\0';
    string statString = to_string(stats[buffer[0]]);
    terminal->drawString(boxRow, boxCol, col, buffer);
    terminal->drawString(boxRow, boxCol + 1, col, statString.c_str());
    boxRow += 1;
    col++;
  }
  string scoreTitle = "Score: ";
  string levelTitle = "Level: ";

  terminal->drawString(3, numCols / 2 - 5, BLUE, levelTitle.c_str());
  terminal->drawString(3, numCols / 2, BLUE, to_string(level).c_str());
  terminal->drawString(4, numCols / 2 - 5, YELLOW, scoreTitle.c_str());
  terminal->drawString(4, numCols / 2, YELLOW, to_string(score).c_str());
  terminal->refresh();
}

//____________________________________________________________________________
void GameGrid::drop(Tetromino *current) {
  while (!bottomCollision()) {
    tetroCoord_ += 10;
    GameGrid::tetrominoSpawn(current);
  }
}

//
void GameGrid::drawLeaderBoard(vector<pair<string, int>> top3) const {
  int pos = numCols / 2 - 19;
  vector<ColorIndex> medals = {YELLOW, GREY, BROWN};
  string mess = "LEADER BOARD";
  int i = 0;
  terminal->drawString(22, pos + 1, WHITE, mess.c_str());
  for (const auto &top : top3) {
    terminal->drawString(24 + i, pos, medals[i], top.first.c_str());
    terminal->drawString(24 + i, pos + 6, medals[i],
                         to_string(top.second).c_str());
    i++;
  }
  terminal->refresh();
}
