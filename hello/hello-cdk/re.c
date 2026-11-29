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

// HCContext "methods" forward declaration
DialectContext* hcContextCopy(const DialectContext* dc);
HCContext* hcContextCreate(void);
void hcContextDestroy(HCContext* c);
void hcContextDestroyBase(DialectContext* dc);
DialectValue hcContextField(
    const DialectContext* dc,
    const DialectFieldName name
);
const char* hcContextRecentField(const DialectContext* dc);
void hcContextSetField(
    DialectContext* dc,
    const DialectFieldName name,
    DialectValue value
);
void hcContextSetRecentField(
    DialectContext* dc,
    const DialectFieldName name
);

// HCContext "methods" implementation
DialectContext* hcContextCopy(const DialectContext* dc) {
    var orig = (const HCContext*)dc;
    var copy = hcContextCreate();
    *copy = *orig;
    copy->didLaunch = orig->didLaunch;
    copy->didSetup = orig->didSetup;
    return (DialectContext *)copy;
}

HCContext* hcContextCreate(void) {
    var inst = (HCContext*)malloc(sizeof(HCContext));
    if (inst == NULL) {
        abort();
    }

    *inst = (HCContext){
        .base = {
            .copy = hcContextCopy,
            .destroy = hcContextDestroyBase,
            .field = hcContextField,
            .recentField = hcContextRecentField,
            .setField = hcContextSetField,
            .setRecentField = hcContextSetRecentField,
        },
        .recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE,
    };

    return inst;
}

void hcContextDestroy(HCContext* c) {
    free(c);
}

void hcContextDestroyBase(DialectContext* dc) {
    hcContextDestroy((HCContext*)dc);
}

DialectValue hcContextField(
    const DialectContext* dc,
    const DialectFieldName name
) {
    var c = (const HCContext*)dc;

    if (strcmp(name, "didLaunch") == 0) {
        return dialectValueBool(c->didLaunch);
    }
    else if (strcmp(name, "didSetup") == 0) {
        return dialectValueBool(c->didSetup);
    }

    return dialectValueString("unknown-field-name");
}

const char* hcContextRecentField(const DialectContext* dc) {
    return ((const HCContext*)dc)->recentField;
}

void hcContextSetField(
    DialectContext* dc,
    const DialectFieldName name,
    DialectValue value
) {
    var c = (HCContext*)dc;

    if (strcmp(name, "didLaunch") == 0) {
        c->didLaunch = value.as.boolean;
    }
    else if (strcmp(name, "didSetup") == 0) {
        c->didSetup = value.as.boolean;
    }
}

void hcContextSetRecentField(
    DialectContext* dc,
    const DialectFieldName name
) {
    dialectFieldNameAssign(((HCContext*)dc)->recentField, name);
}

void logStateChanges(DialectContext* dc) {
    var key = dc->recentField(dc);
    var value = dc->field(dc, key);
    const char* text = 
        value.kind == D_VALUE_BOOL
        ? (value.as.boolean ? "true" : "false")
        : value.as.str;
    fprintf(
        stderr,
        "ИГР HC k/v: '%s'/'%s'\n",
        key,
        text ? text : ""
    );
    dialectValueFree(&value);
}

// Should functions
DialectContext* shouldChangeDidLaunch(DialectContext* dc) {
    var c = (HCContext*)dc;
    if (
        strcmp(c->recentField, "didSetup") == 0 &&
        !c->didLaunch
    ) {
        c->didLaunch = true;
        dialectFieldNameAssign(c->recentField, "didLaunch");
        return dc;
    }

    dialectFieldNameAssign(c->recentField, DIALECT_CONTEXT_RECENT_FIELD_NONE);
    return dc;
}

int main(void) {
    printf("Hello, world\n");

    var c = hcContextCreate();
    var dc = (DialectContext *)c;
    var ctrl = dialectControllerCreate(dc);
    dialectControllerRegisterFunction(ctrl, shouldChangeDidLaunch);
    // Debug
    dialectControllerRegisterCallback(ctrl, logStateChanges);

    dialectControllerSet(ctrl, "didSetup", dialectValueBool(true));

    dialectControllerDestroy(ctrl);
    hcContextDestroy(c);

    return EXIT_SUCCESS;
}
