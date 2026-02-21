#include "unistd.h"
#include "stdio.h"

void zing() {
  char *username;
  username = getlogin();
  printf("Salut %s \n", username);
}