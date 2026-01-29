#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROW 10
#define MAX_COL 5000

int main() {
  FILE *fptr = fopen("in.txt", "r");
  if (fptr == NULL) {
    printf("Unable to open file\n");
    return -1;
  }

  char buffer[5000]; // huge buffer per line
  unsigned long long p1 = 0;
  unsigned long long p2 = 0;
  int matrix[MAX_ROW][MAX_COL];
  int rowSize = 0;
  int colSize = 0;
  int colCount = 0;
  char opArr[5000];
  bool setColSize = true; // for the first loop

  // build matrix and operator array
  while (fgets(buffer, sizeof(buffer), fptr)) {
    buffer[strcspn(buffer, "\n")] = 0; // get rid of \n

    colCount = 0;
    char *pt = strtok(buffer, " ");

    // if last row, build operator array instead
    if (pt[0] == '*' || pt[0] == '+') {
      while (pt != NULL) {
        if (colCount <= colSize) {
          opArr[colCount] = pt[0];
          colCount++;
        }
        pt = strtok(NULL, " ");
      }
    } else {

      // build the matrix
      while (pt != NULL) {
        matrix[rowSize][colCount] = atoi(pt);

        pt = strtok(NULL, " ");
        if (setColSize) {
          colSize++;
        }
        colCount++;
      }

      setColSize = false; // already got the colSize
      rowSize++;
    }
  }

  unsigned long long count = 0;
  for (int i = 0; i < colSize; i++) {
    count = 0;
    for (int j = 0; j < rowSize; j++) {
      if (opArr[i] == 43) { // ASCII for +
        count += matrix[j][i];
      } else {
        if (count == 0) { // can't multiply by 0
          count = 1;
        }
        count *= matrix[j][i];
      }
    }
    p1 += count;
  }

  // part 2
  // grid scanning:
  // https://www.reddit.com/r/adventofcode/comments/1pfhg5t/2025_day_6_part_2_visualization_for_the_sample/
  rewind(fptr);
  char matrix2[MAX_ROW][MAX_COL];

  // build the array, store as char this time
  // rowSize + 1 to include the row of operators this time
  for (int i = 0; i < rowSize + 1; i++) {
    strcpy(matrix2[i], fgets(buffer, sizeof(buffer), fptr));
  }

  int emptySpaceCount = 0;
  char operator = '+';
  char tmp[10];
  int tmpIdx = 0; // ref to top of "stack" for tmp
  unsigned long long result = 0;

  for (int i = 0; i < strlen(matrix2[0]) - 1; i++) {
    for (int j = 0; j < rowSize + 1; j++) {

      if (emptySpaceCount >= 4) {
        p2 += result;
        result = 0;
      }
      if (matrix2[j][i] == ' ') {
        emptySpaceCount++;
      } else if (matrix2[j][i] == '+' || matrix2[j][i] == '*') {
        operator = matrix2[j][i];
      } else { // char is a digit
        tmp[tmpIdx] = matrix2[j][i];
        tmpIdx++;
      }
    }

    // after every col, reset
    // perform arithmetic with appropriate operator
    if (operator == '+') {
      result += atoll(tmp);
    } else {
      if (result == 0) { // can't multiply by 0
        result = 1;
      }
      result *= atoll(tmp);
    }

    tmpIdx = 0;
    memset(tmp, '\0', sizeof(tmp));
    emptySpaceCount = 0;
  }
  p2 += result; // get the last value not captured in the group

  printf("%lld\n", p1);
  printf("%lld\n", p2);

  fclose(fptr);
  return 0;
}
