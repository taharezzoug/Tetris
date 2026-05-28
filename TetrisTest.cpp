#include "./Game.h"
#include "./Tetromino.h"
#include <gtest/gtest.h>

TEST(Tetromino, Rotation) {
  vector<bool> northI = {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0};
  vector<bool> westI = {0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0};

  vector<bool> northT = {1, 1, 1, 0, 1, 0, 0, 0, 0};
  vector<bool> eastT = {0, 0, 1, 0, 1, 1, 0, 0, 1};
  vector<bool> southT = {0, 0, 0, 0, 1, 0, 1, 1, 1};
  vector<bool> westT = {1, 0, 0, 1, 1, 0, 1, 0, 0};

  vector<bool> constO = {1, 1, 1, 1};

  Tetromino *I = new Tetromino(0);
  Tetromino *T = new Tetromino(5);
  Tetromino *O = new Tetromino(6);

  ASSERT_TRUE(I->getShapeVect() == northI);
  ASSERT_TRUE(T->getShapeVect() == northT);
  ASSERT_TRUE(O->getShapeVect() == constO);

  I->rotate(true);
  T->rotate(false);
  ASSERT_TRUE(I->getShapeVect() == westI);
  ASSERT_TRUE(T->getShapeVect() == westT);

  I->rotate(true);
  T->rotate(false);
  ASSERT_TRUE(I->getShapeVect() == northI);
  ASSERT_TRUE(T->getShapeVect() == southT);

  T->rotate(false);
  ASSERT_TRUE(T->getShapeVect() == eastT);

  T->rotate(false);
  ASSERT_TRUE(T->getShapeVect() == northT);

  T->rotate(true);
  ASSERT_TRUE(T->getShapeVect() == eastT);

  O->rotate(true);
  ASSERT_TRUE(O->getShapeVect() == constO);

  O->rotate(true);
  ASSERT_TRUE(O->getShapeVect() == constO);

  delete I;
  delete T;
  delete O;
}

TEST(GameGrid, tetrominoSpawn) {
  Tetromino *I = new Tetromino(0);
  Tetromino *J = new Tetromino(1);
  GameGrid *g = new GameGrid(true);

  g->tetrominoSpawn(I);
  for (int i = 0; i < 14; i++) {
    ASSERT_FALSE(g->grid_[i]);
  }
  for (int i = 14; i < 18; i++) {
    ASSERT_TRUE(g->grid_[i]);
  }
  g->tetrominoSpawn(J);
  ASSERT_TRUE(g->grid_[5]);
  ASSERT_TRUE(g->grid_[15]);
  ASSERT_TRUE(g->grid_[24]);
  ASSERT_TRUE(g->grid_[25]);

  delete I;
  delete J;
  delete g;
}

TEST(GameGrid, bottomCollision) {
  GameGrid *grid = new GameGrid(true);
  for (int i = 190; i < 200; i++) {
    grid->grid_[i] = true;
  }
  for (int i = 200; i < 210; i++) {
    grid->staticGrid_[i] = {true, ColorIndex::BLACK};
  }
  ASSERT_TRUE(grid->bottomCollision());
  for (int i = 190; i < 200; i++) {
    grid->grid_[i] = false;
  }
  for (int i = 100; i < 105; i++) {
    grid->grid_[i] = true;
  }
  ASSERT_FALSE(grid->bottomCollision());

  grid->staticGrid_[106] = {true, ColorIndex::BLACK};
  ASSERT_FALSE(grid->bottomCollision());
  grid->staticGrid_[115] = {true, ColorIndex::BLACK};
  ASSERT_FALSE(grid->bottomCollision());
  grid->staticGrid_[114] = {true, ColorIndex::BLACK};
  ASSERT_TRUE(grid->bottomCollision());
  delete grid;
}

TEST(GameGrid, fullLines) {
  GameGrid *g = new GameGrid(true);
  for (int i = 0; i < 10; i++) {
    g->staticGrid_[2 * i].first = true;
  }
  ASSERT_EQ(g->fullLines(), 0);

  for (int i = 0; i < 10; i++) {
    g->staticGrid_[i].first = true;
  }
  ASSERT_EQ(g->fullLines(), 1);
  ASSERT_EQ(g->fullLines(), 0); // deleteLiens() called

  for (int i = 10; i < 40; i++) {
    g->staticGrid_[i].first = true;
  }
  ASSERT_EQ(g->fullLines(), 3);
  ASSERT_EQ(g->fullLines(), 0);
  delete g;
}

TEST(GameGrid, borderCollision) {
  GameGrid *g = new GameGrid(true);
  ASSERT_FALSE(g->borderCollision(true));
  ASSERT_FALSE(g->borderCollision(false));

  g->grid_[0] = true;
  ASSERT_FALSE(g->borderCollision(true));
  ASSERT_TRUE(g->borderCollision(false));
  g->grid_[0] = false;
  g->grid_[5] = true;
  g->staticGrid_[4].first = true;
  ASSERT_FALSE(g->borderCollision(true));
  ASSERT_TRUE(g->borderCollision(false));
  g->staticGrid_[6].first = true;
  ASSERT_TRUE(g->borderCollision(true));
  ASSERT_TRUE(g->borderCollision(false));
  g->staticGrid_[6].first = false;
  g->staticGrid_[4].first = false;
  g->grid_[9] = true;
  g->grid_[20] = true;
  ASSERT_TRUE(g->borderCollision(true));
  ASSERT_TRUE(g->borderCollision(false));

  delete g;
}

TEST(GameGrid, moveHorizontal) {
  GameGrid *g = new GameGrid(true);
  ASSERT_EQ(g->tetroCoord_, 4);
  g->moveHorizontal(true);
  ASSERT_EQ(g->tetroCoord_, 3);
  g->moveHorizontal(false);
  g->moveHorizontal(false);
  ASSERT_EQ(g->tetroCoord_, 5);
  delete g;
}

TEST(GameGrid, rotationAllowed) {
  GameGrid *g = new GameGrid(true);
  Tetromino *J = new Tetromino(1);

  g->tetrominoSpawn(J);
  ASSERT_NO_THROW(g->rotationAllowed(J, true));
  ASSERT_NO_THROW(g->rotationAllowed(J, false));
  g->moveHorizontal(false);
  g->moveHorizontal(false);
  g->moveHorizontal(false);
  g->moveHorizontal(false);
  g->tetrominoSpawn(J);
  ASSERT_NO_THROW(g->rotationAllowed(J, true));
  ASSERT_NO_THROW(g->rotationAllowed(J, false));
  ASSERT_TRUE(g->grid_[9]);
  ASSERT_TRUE(g->grid_[19]);
  ASSERT_TRUE(g->grid_[29]);
  ASSERT_TRUE(g->grid_[28]);
  ASSERT_FALSE(g->grid_[18]);

  delete g;
  delete J;
}

TEST(GameGrid, roof) {
  GameGrid *g = new GameGrid(true);
  ASSERT_FALSE(g->roof());
  for (int i = 20; i < 200; i++) {
    g->staticGrid_[i].first = true;
  }
  ASSERT_FALSE(g->roof());
  for (int i = 3; i < 20; i++) {
    g->staticGrid_[i].first = true;
  }
  ASSERT_TRUE(g->roof());
  delete g;
}

TEST(GameGrid, drop) {
  GameGrid *g = new GameGrid(true);
  Tetromino *O = new Tetromino(6);
  Tetromino *J = new Tetromino(1);

  g->tetrominoSpawn(O);
  g->drop(O);

  ASSERT_FALSE(g->grid_[190]);
  ASSERT_FALSE(g->grid_[193]);
  ASSERT_TRUE(g->grid_[194]);
  ASSERT_TRUE(g->grid_[195]);
  ASSERT_FALSE(g->grid_[196]);

  g->tetroCoord_ = 4;
  g->tetrominoSpawn(J);
  g->moveHorizontal(false);
  g->moveHorizontal(false);
  g->moveHorizontal(false);
  g->moveHorizontal(false);
  g->moveHorizontal(false);
  g->staticGrid_[49].first = true;
  g->tetrominoSpawn(J);
  g->drop(J);
  ASSERT_TRUE(g->grid_[39]);

  delete J;
  delete O;
  delete g;
}

TEST(Game, updateGameState) {
  Game *g = new Game(true);
  ASSERT_EQ(g->level_, 0);
  ASSERT_EQ(g->score_, 0);
  for (int i = 10; i < 30; i++) {
    g->grid_->staticGrid_[i].first = true;
  }
  g->updateGameState(true);
  ASSERT_EQ(g->score_, 100);
  for (int i = 20; i < 30; i++) {
    g->grid_->staticGrid_[i].first = true;
  }
  g->updateGameState(true);
  for (int i = 0; i < 80; i++) {
    g->grid_->staticGrid_[i].first = true;
  }
  g->updateGameState(true);
  ASSERT_EQ(g->score_, 1340);
  ASSERT_EQ(g->level_, 1);

  delete g;
}

TEST(Game, randomTetromino) {
  Game *g = new Game(true, 0, 'r', 's');

  for (int i = 0; i < 100'000; i++) {
    g->randomTetromino();
  }
  for (const auto &shape : g->getStatistics()) {
    ASSERT_TRUE(shape.second < 16'000);
  }

  delete g;
}
