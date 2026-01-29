#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  FILE *fptr = fopen("in.txt", "r");
  char buffer[2000];
  unsigned long long p1 = 0;

  if (fptr == NULL) {
    printf("Unable to open file\n");
    return 1;
  }

  fgets(buffer, sizeof(buffer), fptr);

  // necessary pointers for the strtok_r
  char *saveptr = NULL;
  char *saveptr2 = NULL;

  char *pt = (strtok_r(buffer, ",", &saveptr));
  while (pt != NULL) {
    char *startRangeStr = NULL;
    char *endRangeStr = NULL;

    // get startRange
    char *pt2 = (strtok_r(pt, "-", &saveptr2));
    startRangeStr = pt2;

    // get endRange
    pt2 = (strtok_r(NULL, "-", &saveptr2));
    endRangeStr = pt2;

    unsigned long long startRangeInt = atoll(startRangeStr);
    unsigned long long endRangeInt = atoll(endRangeStr);

    char str[100]; // placeholder to store string being processed
    const long int base = 10;

    for (unsigned long long i = startRangeInt; i <= endRangeInt; i++) {
      sprintf(str, "%llu", i); // convert to string

      if ((strlen(str) % 2) == 0) {
        // https://stackoverflow.com/questions/32016815/split-integer-into-two-separate-integers
        int divisor = base;
        while (i / divisor > divisor) {
          divisor *= base;
        }

        if ((i / divisor) == (i % divisor)) {
          p1 += i;
        }
      }
    }
    pt = strtok_r(NULL, ",", &saveptr);
  }

  printf("p1: %llu\n", p1);
  fclose(fptr);
  return 0;
}
