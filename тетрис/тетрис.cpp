#include <iostream>

using namespace std;

const int FIELD_WIDTH = 10;
const int FIELD_HEIGHT = 20;

int field[FIELD_HEIGHT][FIELD_WIDTH];

void drawField(int removedRows) {
  for (int row = 0; row < FIELD_HEIGHT; ++row) {
    for (int col = 0; col < FIELD_WIDTH; ++col) {
      cout << (field[row][col] ? '#' : '.');
    }
    cout << "\n";
  }
  cout << "Removed rows: " << removedRows << "\n";
}

int main() {
  drawField(0);
  return 0;
}