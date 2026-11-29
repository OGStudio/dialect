#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define DIALECT_CONTEXT_IMPLEMENTATION
#define DIALECT_CONTROLLER_IMPLEMENTATION
#define REGISTER_ONELINERS_IMPLEMENTATION
#include "../../core/c/DialectContext.h"
#include "../../core/c/DialectController.h"
#include "../../core/c/registerOneliners.h"

#define var __auto_type

// State

typedef struct {
    DialectContext base;

    bool didLaunch;
    bool didSetup;

    DialectFieldName recentField;
} HCContext;

// Forward declaration
DialectContext* hcContextCopy(const DialectContext* dc);
HCContext* hcContextCreate(void);
void hcContextDestroy(HCContext* c);
void hcContextDestroyBase(DialectContext* dc);

// Implementation
DialectContext* hcContextCopy(const DialectContext* dc) {
    var orig = (const HCContext*)dc;
    var copy = hcContextCreate();
    *copy = *orig;
    copy->didLaunch = orig->didLaunch;
    copy->didSetup = orig->didSetup;
    return (DialectContext *)copy;
}

int main(void) {

  printf("Hello, world\n");

  return EXIT_SUCCESS;
}
