#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  unsigned long long start;
  unsigned long long end;
} Range;

// function needed for qsort
int compare(const void *a, const void *b) {
  Range range_a = *(Range *)a;
  Range range_b = *(Range *)b;

  // compare function can only return int, not unsigned long long
  if (range_a.start < range_b.start) {
    return -1;
  } else if (range_a.start > range_b.start) {
    return 1;
  } else {
    return 0;
  }
}

int main() {
  char buffer[1024];
  FILE *fptr = fopen("in.txt", "r");

  if (fptr == NULL) {
    printf("Unable to open file\n");
    return 1;
  }

  int p1 = 0;
  unsigned long long p2 = 0;

  bool loopingIngredientList = false;
  int arrCount = 0;

  Range rangeArr[200];

  while (fgets(buffer, sizeof(buffer), fptr)) {
    if (strcmp(buffer, "\n") == 0) { // find empty line
      loopingIngredientList = true;
    }

    if (loopingIngredientList) {
      if (atoll(buffer) != 0) { // don't count the empty line
        for (int i = 0; i < arrCount; i++) {
          if (atoll(buffer) > rangeArr[i].start &&
              atoll(buffer) <= rangeArr[i].end) {
            p1++;
            break;
          }
        }
      }
    } else { // looping the ranges, set the array
      rangeArr[arrCount].start = atoll(strtok(buffer, "-"));
      rangeArr[arrCount].end = atoll(strtok(NULL, "-"));
      arrCount++;
    }
  }

  // part 2
  qsort(rangeArr, arrCount, sizeof(rangeArr[0]), compare);

  unsigned long long currEnd = 0;
  for (int i = 0; i < arrCount; i++) {
    if (rangeArr[i].start > currEnd) {
      p2 += rangeArr[i].end - rangeArr[i].start + 1;

      currEnd = rangeArr[i].end;
    } else {
      if (rangeArr[i].end > currEnd) {
        p2 += rangeArr[i].end - currEnd;
        currEnd = rangeArr[i].end;
      }
    }
  }

  printf("%d\n", p1);
  printf("%llu\n", p2);
  return 0;
}
