#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  FILE *fptr = fopen("in.txt", "r");
  char buffer[1024] = {0};

  int p1 = 0;
  unsigned long long p2 = 0;

  if (fptr == NULL) {
    printf("Could not open the file\n");
    return 1;
  }

  while (fgets(buffer, sizeof(buffer), fptr)) {
    buffer[strcspn(buffer, "\n")] = 0; // get rid of \n
    int pos = 0;
    int largest = 0;
    int largest2 = 0;
    char selectedBatt[30];

    // first loop has to exclude the last digit
    for (int i = 0; i < strlen(buffer) - 1; i++) {
      if (buffer[i] > largest) {
        largest = buffer[i];
        pos = i;
      }
    }

    for (int i = pos + 1; i < strlen(buffer); i++) {
      if (buffer[i] > largest2) {
        largest2 = buffer[i];
      }
    }

    // sprintf convert to string, - '0' converts char to int
    sprintf(selectedBatt, "%d%d", largest - '0', largest2 - '0');
    p1 += atoi(selectedBatt);
  }

  // part 2
  rewind(fptr); // rewind file pointer back to start of file for part 2
  while (fgets(buffer, sizeof(buffer), fptr)) {
    buffer[strcspn(buffer, "\n")] = 0;

    int largest = 0;
    int pos = 0;
    char selectedBatt[12];

    for (int i = 11; i > -1; i--) {
      largest = 0;
      for (int j = pos; j < strlen(buffer) - i; j++) {
        if (buffer[j] > largest) {
          largest = buffer[j];
          pos = j + 1;
        }
      }
      // set selectedBatt from 0 .. 12
      selectedBatt[11 - i] = largest; // already a char, no need to - '0'
    }
    p2 += atoll(selectedBatt);
  }
  printf("%d\n", p1);
  printf("%lld\n", p2);
  fclose(fptr);
  return 0;
}
