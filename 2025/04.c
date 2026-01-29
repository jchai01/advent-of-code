#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_ROW 150
#define MAX_COL 150

int main() {
  FILE *fptr = fopen("in.txt", "r");
  char buffer[1024];

  if (fptr == NULL) {
    printf("Could not open the file\n");
    return 1;
  }

  int p1 = 0;
  int p2 = 0;
  char matrix[MAX_ROW][MAX_COL];
  char matrix2[MAX_ROW][MAX_COL]; // temp state for 2d array manipulation

  int row = 0;
  int col = 0;
  while (fgets(buffer, sizeof(buffer), fptr)) {
    if (col == 0) {
      col = strlen(buffer) - 1;
    }
    for (int i = 0; i < col; i++) {
      matrix[row][i] = buffer[i];
      matrix2[row][i] = buffer[i];
    }
    row++;
  }

  bool firstLoop = true; // for part 1
  int count = 0;
  // total rolls that can be removed for each iteration through 2d array
  int totalCount = 0;

  for (;;) {
    totalCount = 0;

    for (int i = 0; i < row; i++) {
      for (int j = 0; j < col; j++) {
        count = 0;
        if (matrix[i][j] == '@') {

          if (j - 1 >= 0) { // bounds checking
            // check left
            if (matrix[i][j - 1] == '@') {
              count++;
            }
          }

          if (j + 1 < col) {
            // check right
            if (matrix[i][j + 1] == '@') {
              count++;
            }
          }

          if (i - 1 >= 0) {
            // check top
            if (matrix[i - 1][j] == '@') {
              count++;
            }
          }

          if (i + 1 < row) {
            // check bottom
            if (matrix[i + 1][j] == '@') {
              count++;
            }
          }

          if (i - 1 >= 0 && j - 1 >= 0) {
            // check top left
            if (matrix[i - 1][j - 1] == '@') {
              count++;
            }
          }

          if (i - 1 >= 0 && j + 1 < col) {
            // check top right
            if (matrix[i - 1][j + 1] == '@') {
              count++;
            }
          }

          if (i + 1 < row && j - 1 >= 0) {
            // check bottom left
            if (matrix[i + 1][j - 1] == '@') {
              count++;
            }
          }

          if (i + 1 < row && j + 1 < col) {
            // check bottom right
            if (matrix[i + 1][j + 1] == '@') {
              count++;
            }
          }

          if (count < 4) {
            p2++;
            totalCount++;
            matrix2[i][j] = '.';
          }
        }
      }
    }

    if (firstLoop) {
      p1 = totalCount;
      firstLoop = false;
    }
    if (totalCount == 0) {
      break;
    }
    memcpy(matrix, matrix2, sizeof(char) * MAX_ROW * MAX_COL);
  }

  printf("%d\n", p1);
  printf("%d\n", p2);

  return 0;
}
