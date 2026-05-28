#include "./Tetromino.h"

//____________________________________________________________________________
void Tetromino::rotate(bool right) {
  // only different case of rotation because I has only 2 possible ways
  // the formula below would make a "real" rotation which would result in 4
  // possible ways
  if (shape_.second == 'I') {
    if (shape_.first == I.first) {
      shape_.first = {0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0};
    } else {
      shape_.first = I.first;
    }
  } else {
    vector<bool> rotated(boxSize_ * boxSize_, 0);
    // formula for square matrix rotation (clockwise - anticlockwise)
    for (int i = 0; i < boxSize_; ++i) {
      for (int j = 0; j < boxSize_; ++j) {
        if (right) {
          rotated[j * boxSize_ + (boxSize_ - 1 - i)] =
              shape_.first[i * boxSize_ + j];
        } else {
          rotated[(boxSize_ - 1 - j) * boxSize_ + i] =
              shape_.first[i * boxSize_ + j];
        }
      }
    }
    shape_.first = rotated;
  }
}
