#include "./Game.h"
#include "./GameGrid.h"
#include "./Tetromino.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <unistd.h>
#include <vector>

string userName;
map<string, int> scores;
string fileName = "highscore.csv";

// Reads the stored highscores and puts them in a map
void readHighScore(const string &filename) {
  ifstream file(filename);
  if (!file.is_open()) {
    cerr << "File couldn't be open" << endl;
  } else {
    string line;
    while (getline(file, line)) {
      stringstream ss(line);
      string name;
      string score;

      if (getline(ss, name, ',') && getline(ss, score)) {
        if (scores[name] < stoi(score)) {
          scores[name] = stoi(score);
        }
      }
    }
  }
}

// Writes new scores with usernam in the csv file
void writeScores(string &name, int score, const string &fileName) {
  ofstream file;
  file.open(fileName, ios::app);
  file << "\n" << name << ", " << to_string(score);
  file.close();
}

void launchTetris(int level = 0, char rotRight = 's', char rotLeft = 'a') {
  readHighScore(fileName);
  vector<pair<string, int>> sorted(scores.begin(), scores.end());
  sort(
      sorted.begin(), sorted.end(),
      [](const std::pair<std::string, int> &a,
         const std::pair<std::string, int> &b) { return a.second > b.second; });
  for (size_t i = 0; i < 3 && i < sorted.size(); ++i) {
    top3.push_back(sorted[i]);
  }
  cout << "Enter username abreviation: ";
  cin >> userName;
  Game *g = new Game(false, level, rotLeft, rotRight);
  while (!g->isGameOver()) {
    for (int i = 0; i < g->getGameSpeed(); i++) {
      usleep(1'000'000 / 60);
      if (g->processKey()) {
        break;
      };
    }
    g->updateGameState(true);
  }
  writeScores(userName, g->getScore(), fileName);
  delete g;
}

int main(int argc, char **argv) {
  if (argc != 4) {
    if (argc != 1) {
      cout << "TetrisMain executable takes either 0 args or 3:" << endl;
      cout << "./TetrisMain [level](int) [left rotation key](char) [right "
              "rotation key](char)"
           << endl;
      cout << "Example: ./TetrisMain 1 a s" << endl;
      return 1;
    }
    launchTetris();
    return 0;
  } else {
    int level = atoi(argv[1]);
    char rotRight = argv[2][0]; // if a string is given, take the first char
    char rotLeft = argv[3][0];
    launchTetris(level, rotRight, rotLeft);
    return 0;
  }
}