#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int FIELD_WIDTH = 10;
const int FIELD_HEIGHT = 20;
const int SHAPE_COUNT = 4;
const int SQUARE_SHAPE = 1;

struct Point {
  int row;
  int col;
};

Point SHAPES[SHAPE_COUNT][4] = {
    { { 0, -1 },{ 0, 0 },{ 0, 1 },{ 0, 2 } },
    { { 0, 0 },{ 0, 1 },{ 1, 0 },{ 1, 1 } },
    { { 0, -1 },{ 0, 0 },{ 0, 1 },{ 1, 0 } },
    { { 0, -1 },{ 0, 0 },{ 0, 1 },{ 1, -1 } }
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

bool canPlace(Piece piece) {
  for (Point cell : piece.cells) {
    int row = piece.centerRow + cell.row;
    int col = piece.centerCol + cell.col;
    bool outOfField = row < 0 || row >= FIELD_HEIGHT || col < 0 || col >= FIELD_WIDTH;
    if (outOfField || field[row][col] != 0) {
      return false;
    }
  }
  return true;
}

bool tryReplace(Piece& currentPiece, Piece newPiece) {
  if (!canPlace(newPiece)) {
    return false;
  }
  currentPiece = newPiece;
  return true;
}

void lockPiece(Piece piece) {
  for (Point cell : piece.cells) {
    field[piece.centerRow + cell.row][piece.centerCol + cell.col] = 1;
  }
}

int removeFullRows() {
  int removedCount = 0;
  int row = FIELD_HEIGHT - 1;
  while (row >= 0) {
    bool isFull = true;
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      if (field[row][col] == 0) {
        isFull = false;
      }
    }
    if (!isFull) {
      --row;
      continue;
    }
    for (int upperRow = row; upperRow > 0; --upperRow) {
      for (int col = 0; col < FIELD_WIDTH; ++col) {
        field[upperRow][col] = field[upperRow - 1][col];
      }
    }
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      field[0][col] = 0;
    }
    ++removedCount;
  }
  return removedCount;
}

void drawField(Piece piece, int removedRows) {
  char screen[FIELD_HEIGHT][FIELD_WIDTH + 1];
  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      screen[row][col] = field[row][col] ? '#' : '.';
    }
    screen[row][FIELD_WIDTH] = '\0';
  }
  for (Point cell : piece.cells) {
    screen[piece.centerRow + cell.row][piece.centerCol + cell.col] = '@';
  }
  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    cout << screen[row] << "\n";
  }
  cout << "Removed rows: " << removedRows << "\n"
    << "a - left, d - right, w - rotate, s - skip\n";
}

int main() {
  srand(time(0));
  int removedRows = 0;
  Piece currentPiece = createPiece(rand() % SHAPE_COUNT);

  while (true) {
    drawField(currentPiece, removedRows);
    cout << "Command: ";
    char command;
    if (!(cin >> command)) {
      break;
    }

    Piece movedPiece = currentPiece;
    if (command == 'a') {
      --movedPiece.centerCol;
    }
    else if (command == 'd') {
      ++movedPiece.centerCol;
    }
    else if (command == 'w' && currentPiece.shapeType != SQUARE_SHAPE) {
      for (int i = 0; i < 4; ++i) {
        movedPiece.cells[i].row = currentPiece.cells[i].col;
        movedPiece.cells[i].col = -currentPiece.cells[i].row;
      }
    }
    tryReplace(currentPiece, movedPiece);

    Piece loweredPiece = currentPiece;
    ++loweredPiece.centerRow;
    if (!tryReplace(currentPiece, loweredPiece)) {
      lockPiece(currentPiece);
      removedRows += removeFullRows();
      currentPiece = createPiece(rand() % SHAPE_COUNT);
      if (!canPlace(currentPiece)) {
        cout << "Game over! Removed rows: " << removedRows << "\n";
        break;
      }
    }
  }
  return 0;
}
