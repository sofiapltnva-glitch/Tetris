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

struct Piece {
  int shapeType;
  int centerRow;
  int centerCol;
  Point cells[4];
};

int field[FIELD_HEIGHT][FIELD_WIDTH];

Piece createPiece(int shapeType) {
  Piece piece = { shapeType, 1, 4 };
  for (int i = 0; i < 4; ++i) {
    piece.cells[i] = SHAPES[shapeType][i];
  }
  return piece;
}

bool canPlace(Piece piece) {
  for (Point cell : piece.cells) {
    int row = piece.centerRow + cell.row;
    int col = piece.centerCol + cell.col;
    if (row < 0 || row >= FIELD_HEIGHT || col < 0 || col >= FIELD_WIDTH) {
      return false;
    }
    if (field[row][col] != 0) {
      return false;
    }
  }
  return true;
}

void rotatePiece(Piece& piece) {
  if (piece.shapeType == SQUARE_SHAPE) {
    return;
  }
  for (int i = 0; i < 4; ++i) {
    int oldRow = piece.cells[i].row;
    piece.cells[i].row = piece.cells[i].col;
    piece.cells[i].col = -oldRow;
  }
}

void lockPiece(Piece piece) {
  for (Point cell : piece.cells) {
    field[piece.centerRow + cell.row][piece.centerCol + cell.col] = 1;
  }
}

bool isRowFull(int row) {
  for (int col = 0; col < FIELD_WIDTH; ++col) {
    if (field[row][col] == 0) {
      return false;
    }
  }
  return true;
}

int removeFullRows() {
  int targetRow = FIELD_HEIGHT - 1;
  for (int row = FIELD_HEIGHT - 1; row >= 0; --row) {
    if (!isRowFull(row)) {
      for (int col = 0; col < FIELD_WIDTH; ++col) {
        field[targetRow][col] = field[row][col];
      }
      --targetRow;
    }
  }
  int removedCount = targetRow + 1;
  for (int row = 0; row <= targetRow; ++row) {
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      field[row][col] = 0;
    }
  }
  return removedCount;
}

bool isPieceCell(Piece piece, int row, int col) {
  for (Point cell : piece.cells) {
    if (piece.centerRow + cell.row == row && piece.centerCol + cell.col == col) {
      return true;
    }
  }
  return false;
}

void drawField(Piece piece, int removedRows) {
  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      if (isPieceCell(piece, row, col)) {
        cout << '@';
      }
      else if (field[row][col] != 0) {
        cout << '#';
      }
      else {
        cout << '.';
      }
    }
    cout << "\n";
  }
  cout << "Removed rows: " << removedRows << "\n"
    << "a - left, d - right, w - rotate, s - skip\n";
}

int main() {
  srand(time(0));
  int removedRows = 0;
  Piece piece = createPiece(rand() % SHAPE_COUNT);

  while (true) {
    drawField(piece, removedRows);
    cout << "Command: ";
    char command;
    if (!(cin >> command)) {
      break;
    }

    Piece moved = piece;
    if (command == 'a') {
      --moved.centerCol;
    }
    else if (command == 'd') {
      ++moved.centerCol;
    }
    else if (command == 'w') {
      rotatePiece(moved);
    }
    if (canPlace(moved)) {
      piece = moved;
    }

    Piece lowered = piece;
    ++lowered.centerRow;
    if (canPlace(lowered)) {
      piece = lowered;
      continue;
    }

    lockPiece(piece);
    removedRows += removeFullRows();
    piece = createPiece(rand() % SHAPE_COUNT);
    if (!canPlace(piece)) {
      cout << "Game over! Removed rows: " << removedRows << "\n";
      break;
    }
  }
  return 0;
}
