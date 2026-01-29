#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  FILE *fptr = fopen("in.txt", "r");
  char buffer[1024] = {0};

  int dial = 50; // current number the dial is pointing to
  int p1 = 0;
  int p2 = 0;

  if (fptr == NULL) {
    printf("Could not open the file\n");
    return 1;
  }

  while (fgets(buffer, sizeof(buffer), fptr)) {
    char temp[10] = ""; // to store moveStep
    char direction;

    for (int i = 0; sizeof(buffer); i++) {
      if (buffer[i] != '\n') {
        if (i == 0) {
          direction = (char)buffer[i];
        } else {
          strncat(temp, &buffer[i], 1);
        }
      } else {
        int startLocation = dial;
        int moveStep = atoi(temp) % 100;
        int revolutions = atoi(temp) / 100;

        if (direction == 'L') {
          dial -= moveStep;
          if (dial < 0) {
            dial = 100 + dial; // dial is always negative in this case
            if (startLocation != 0 && dial != 0) {
              /* printf("count (pass through)\n"); */
              p2++;
            }
          }
        } else {
          dial += moveStep;
          if (dial > 99) {
            dial = dial - 100;
            if (startLocation != 0 && dial != 0) {
              /* printf("count (pass through)\n"); */
              p2++;
            }
          }
        }
        if (startLocation != 0 && dial == 0) {
          /* printf("count (hit zero)\n"); */
          p1++;
          p2++;
        }
        p2 += revolutions;
        break;
      }
    }
  }

  printf("%d\n", p1);
  printf("%d\n", p2);
  fclose(fptr);
  return 0;
}
