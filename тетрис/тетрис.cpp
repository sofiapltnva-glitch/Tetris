#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int FIELD_WIDTH = 10;
const int FIELD_HEIGHT = 20;
const int SHAPE_COUNT = 3;

struct Point {
  int row;
  int col;
};

const Point SHAPES[SHAPE_COUNT][4] = {
    { { 0, -1 },{ 0, 0 },{ 0, 1 },{ 0, 2 } },
    { { 0, 0 },{ 0, 1 },{ 1, 0 },{ 1, 1 } },
    { { 0, -1 },{ 0, 0 },{ 0, 1 },{ 1, 0 } }
};

int field[FIELD_HEIGHT][FIELD_WIDTH];

struct Piece {
  int shapeType;
  int centerRow;
  int centerCol;
  Point cells[4];
};

Piece createPiece(int shapeType) {
  Piece piece;
  piece.shapeType = shapeType;
  piece.centerRow = 1;
  piece.centerCol = 4;
  for (int i = 0; i < 4; ++i) {
    piece.cells[i] = SHAPES[shapeType][i];
  }
  return piece;
}

void drawField(const Piece& piece, int removedRows) {
  char screen[FIELD_HEIGHT][FIELD_WIDTH + 1];
  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      screen[row][col] = field[row][col] ? '#' : '.';
    }
    screen[row][FIELD_WIDTH] = '\0';
  }
  for (const Point& cell : piece.cells) {
    screen[piece.centerRow + cell.row][piece.centerCol + cell.col] = '@';
  }
  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    cout << screen[row] << "\n";
  }
  cout << "Removed rows: " << removedRows << "\n";
}

int main() {
  srand(time(0));
  Piece currentPiece = createPiece(rand() % SHAPE_COUNT);
  drawField(currentPiece, 0);
  return 0;
}