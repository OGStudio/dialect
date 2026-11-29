#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define DIALECT_CONTEXT_IMPLEMENTATION
#define DIALECT_CONTROLLER_IMPLEMENTATION
#define REGISTER_ONELINERS_IMPLEMENTATION
#include "../../core/c/DialectContext.h"
#include "../../core/c/DialectController.h"
#include "../../core/c/registerOneliners.h"

int main(void) {

  printf("Hello, world\n");

  return EXIT_SUCCESS;
}
