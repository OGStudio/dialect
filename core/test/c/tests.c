// C port of core/test/swift/tests.swift
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    D_VALUE_NONE = 0,
    D_VALUE_BOOL,
    D_VALUE_STRING,
    D_VALUE_INT,
} DialectValueKind;

struct DialectValue {
    DialectValueKind kind;
    union {
        bool boolean;
        int integer;
        char* str; // owned copy when kind == D_VALUE_STRING
    } as;
};

#define DIALECT_CONTROLLER_IMPLEMENTATION
#define DIALECT_STD_FUN_IMPLEMENTATION_BOOL
#define DIALECT_STD_FUN_IMPLEMENTATION_INT
#define DIALECT_STD_FUN_IMPLEMENTATION_NONE
#define DIALECT_STD_FUN_IMPLEMENTATION_STRING
#define DIALECT_STD_FUN_IMPLEMENTATION
#define REGISTER_ONELINERS_IMPLEMENTATION
#include "DialectController.h"
#include "dialectStdFun.h"
#include "registerOneliners.h"

#define var __auto_type

void dialectValueFree(DialectValue* v) {
    if (
        v != NULL &&
        v->kind == D_VALUE_STRING
    ) {
        free(v->as.str);
        v->as.str = NULL;
    }
}

const struct {
    int didLaunch;
    int host;
    int sometimes;
} F = {
    .didLaunch = 1,
    .host = 2,
    .sometimes = 3,
};

// Sample Context used for testing
typedef struct {
    DialectContext base; // first member -> cast between DialectContext* and ExampleContext*
    bool didLaunch;
    char* host;
    char* sometimes; // NULL = .none
    int recentField;
} ExampleContext;

ExampleContext* exampleContextCreate(void);
void exampleContextDestroy(ExampleContext* c);
void exampleContextDestroyBase(DialectContext* ctx);
DialectValue exampleContextField(
    const DialectContext* ctx,
    int field
);
int exampleContextRecentField(const DialectContext* ctx);
void exampleContextSetField(
    DialectContext* ctx,
    int field,
    DialectValue value
);
void exampleContextSetRecentField(
    DialectContext* ctx,
    int field
);

DialectContext* exampleContextCopy(const DialectContext* ctx) {
    var c = (const ExampleContext*)ctx;
    var inst = exampleContextCreate();
    *inst = *c;
    inst->host = c->host != NULL ? strdup(c->host) : NULL;
    inst->sometimes = c->sometimes != NULL ? strdup(c->sometimes) : NULL;
    return (DialectContext *)inst;
}

ExampleContext* exampleContextCreate(void) {
    var inst = (ExampleContext*)malloc(sizeof(ExampleContext));
    if (inst == NULL) {
        abort();
    }
    *inst = (ExampleContext){
        .base = {
            .copy = exampleContextCopy,
            .destroy = exampleContextDestroyBase,
            .field = exampleContextField,
            .recentField = exampleContextRecentField,
            .setField = exampleContextSetField,
            .setRecentField = exampleContextSetRecentField,
        },
        .recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE,
    };
    return inst;
}

void exampleContextDestroy(ExampleContext* c) {
    free(c->host);
    free(c->sometimes);
    free(c);
}

void exampleContextDestroyBase(DialectContext* ctx) {
    exampleContextDestroy((ExampleContext*)ctx);
}

DialectValue exampleContextField(
    const DialectContext* ctx,
    int field
) {
    var c = (const ExampleContext*)ctx;
    if (field == F.didLaunch) {
        return dialectValueBool(c->didLaunch);
    } else if (field == F.host) {
        return dialectValueString(c->host);
    } else if (field == F.sometimes) {
        return c->sometimes != NULL ? dialectValueString(c->sometimes) : dialectValueNone();
    }

    return dialectValueString("unknown-field-name");
}

int exampleContextRecentField(const DialectContext* ctx) {
    return ((const ExampleContext*)ctx)->recentField;
}

void exampleContextSetField(
    DialectContext* ctx,
    int field,
    DialectValue value
) {
    var c = (ExampleContext*)ctx;
    if (field == F.didLaunch) {
        c->didLaunch = value.as.boolean;
    } else if (field == F.host) {
        free(c->host);
        c->host = strdup(value.as.str);
    } else if (field == F.sometimes) {
        free(c->sometimes);
        c->sometimes = value.kind == D_VALUE_NONE ? NULL : strdup(value.as.str);
    }
}

void exampleContextSetRecentField(
    DialectContext* ctx,
    int field
) {
    ((ExampleContext*)ctx)->recentField = field;
}

// Should function for altering context
DialectContext* shouldChangeDidLaunch(DialectContext* ctx) {
    var c = (ExampleContext*)ctx;
    if (c->recentField == F.host) {
        c->didLaunch = true;
        c->recentField = F.didLaunch;
        return ctx;
    }

    c->recentField = DIALECT_CONTEXT_RECENT_FIELD_NONE;
    return ctx;
}

// Validate field access by ID
bool t01_ExampleContext_field(void) {
    var c = exampleContextCreate();
    c->host = strdup("abc");
    var dc = (DialectContext *)c;
    var host = dc->field(dc, F.host);
    bool ok = strcmp(c->host, host.as.str) == 0;
    dialectValueFree(&host);
    exampleContextDestroy(c);
    return ok;
}

// Validate field access by ID for optional value
bool t02_ExampleContext_field_optional(void) {
    var c = exampleContextCreate();
    var dc = (DialectContext *)c;

    var sometimes = dc->field(dc, F.sometimes);
    bool wasEmpty = sometimes.kind == D_VALUE_NONE;
    dialectValueFree(&sometimes);

    c->sometimes = strdup("def");
    sometimes = dc->field(dc, F.sometimes);
    bool matches = strcmp(c->sometimes, sometimes.as.str) == 0;
    dialectValueFree(&sometimes);

    exampleContextDestroy(c);
    return wasEmpty && matches;
}

// Validate changing field value by ID
bool t03_ExampleContext_setField(void) {
    var c = exampleContextCreate();
    c->didLaunch = true;
    var dc = (DialectContext *)c;
    dc->setField(dc, F.didLaunch, dialectValueBool(false));
    bool ok = (c->didLaunch == false);
    exampleContextDestroy(c);
    return ok;
}

// Validate changing field optional value by ID
bool t04_ExampleContext_setField_optional(void) {
    var c = exampleContextCreate();
    c->sometimes = strdup("anything");
    var dc = (DialectContext *)c;
    dc->setField(dc, F.sometimes, dialectValueNone());
    var sometimes = dc->field(dc, F.sometimes);
    bool cleared = sometimes.kind == D_VALUE_NONE;
    dialectValueFree(&sometimes);

    sometimes = dialectValueString("make it quick");
    dc->setField(dc, F.sometimes, sometimes);
    dialectValueFree(&sometimes);
    sometimes = dc->field(dc, F.sometimes);
    bool matches = sometimes.kind == D_VALUE_STRING &&
        strcmp(sometimes.as.str, "make it quick") == 0;
    dialectValueFree(&sometimes);

    exampleContextDestroy(c);
    return cleared && matches;
}

// Validate executeFunctions() and set()
bool t05_DialectController_executeFunctions_set(void) {
    var c = exampleContextCreate();
    var dc = (DialectContext *)c;
    var ctrl = dialectControllerCreate(dc);

    // Disable the execution of executeFunctions() for testing purpose
    ctrl->isProcessingQueue = true;

    var host = dialectValueString("123");
    dialectControllerSet(ctrl, F.host, host);
    dialectValueFree(&host);

    dialectControllerRegisterFunction(ctrl, shouldChangeDidLaunch);

    // Apply `host` value
    dialectControllerExecuteFunctions(ctrl);
    // Apply `didLaunch` value
    dialectControllerExecuteFunctions(ctrl);

    bool ok = c->didLaunch && strcmp(c->host, "123") == 0;

    dialectControllerDestroy(ctrl);
    exampleContextDestroy(c);
    return ok;
}

// Validate processQueue()
bool t06_DialectController_processQueue(void) {
    var c = exampleContextCreate();
    var dc = (DialectContext *)c;
    var ctrl = dialectControllerCreate(dc);

    dialectControllerRegisterFunction(ctrl, shouldChangeDidLaunch);
    var host = dialectValueString("123");
    dialectControllerSet(ctrl, F.host, host);
    dialectValueFree(&host);

    bool ok = c->didLaunch;

    dialectControllerDestroy(ctrl);
    exampleContextDestroy(c);
    return ok;
}

const char* g_callbackHost;
void cbHost(DialectContext* ctx) {
    var c = (const ExampleContext*)ctx;
    g_callbackHost = c->host;
}

// Validate registerFieldCallback() if an expected field was changed
bool t07_DialectController_registerFieldCallback_match(void) {
    var c = exampleContextCreate();
    var dc = (DialectContext *)c;
    g_callbackHost = NULL;
    c->host = strdup("123");
    c->recentField = F.host;
    var ctrl = dialectControllerCreate(dc);

    dialectControllerRegisterFieldCallback(ctrl, F.host, &cbHost);
    dialectControllerReportContext(ctrl);

    bool ok = g_callbackHost != NULL && strcmp(c->host, g_callbackHost) == 0;
    g_callbackHost = NULL;
    dialectControllerDestroy(ctrl);
    exampleContextDestroy(c);
    return ok;
}

// Validate registerFieldCallback() if an unexpected field was changed, i.e.,
// callback should not be called
bool t08_DialectController_registerFieldCallback_mismatch(void) {
    var c = exampleContextCreate();
    var dc = (DialectContext *)c;
    g_callbackHost = NULL;
    c->host = strdup("123");
    c->recentField = F.host;
    var ctrl = dialectControllerCreate(dc);

    dialectControllerRegisterFieldCallback(ctrl, F.didLaunch, &cbHost);
    dialectControllerReportContext(ctrl);

    bool ok = g_callbackHost == NULL;
    g_callbackHost = NULL;
    dialectControllerDestroy(ctrl);
    exampleContextDestroy(c);
    return ok;
}

size_t g_callbackCount;

void cbCount(DialectContext* ctx) {
    (void)ctx;
    g_callbackCount++;
}

// Validate that both oneliners run when their field changes.
bool t09_ExampleContext_registerOneliners(void) {
    g_callbackCount = 0;
    var c = exampleContextCreate();
    var dc = (DialectContext *)c;
    var ctrl = dialectControllerCreate(dc);
    const DialectOneliner oneliners[] = {
        {F.host, cbCount},
        {F.host, cbCount},
    };
    dialectRegisterOneliners(ctrl, oneliners, sizeof(oneliners) / sizeof(oneliners[0]));

    var host = dialectValueString("abc");
    dialectControllerSet(ctrl, F.host, host);
    dialectValueFree(&host);

    bool ok = g_callbackCount == 2;
    dialectControllerDestroy(ctrl);
    exampleContextDestroy(c);
    return ok;
}
