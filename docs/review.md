# Code review guide

These rules record the decisions made while building and reviewing
[`hello-cdk`](../hello/hello-cdk). Apply them to changed code within their
stated scope and cite the rule ID in review findings. Check the current source
before applying a historical example. [Dialect development guide](../AGENTS.md)

The rule IDs and evidence notes follow [Git Budget's review guide](../../git-budget/docs/review.md).
The C style, source ownership, and verification checks draw on
[mj's code style](../../mj/docs/codestyle.md),
[code generation rules](../../mj/docs/code-ai-rules.md),
[component ownership guide](../../mj/docs/components-over-platforms.md),
[mirroring guide](../../mj/docs/mirror.md), and
[`hello-platform` walkthrough](../../mj/docs/hello-platform.md).
Commit IDs in this guide refer to Dialect unless another project is named.
Chat evidence identifies a decision made in the `hello-cdk` interaction.

## Rule index

- [C form and naming](#c-form-and-naming) (R001–R004)
- [Dialect and C value ownership](#dialect-and-c-value-ownership) (R005–R010)
- [Terminal lifecycle and presentation](#terminal-lifecycle-and-presentation) (R011–R017)
- [Build and verification](#build-and-verification) (R018–R021)
- [Reference revisions and verification record](#reference-revisions-and-verification-record)

## C form and naming

### R001 Multiline C parameters

**C · Source check**

Put each parameter of a declaration or definition with two or more parameters
on its own line. The opening parenthesis follows the function name and the
closing parenthesis gets its own line. Ordinary call sites can stay compact.

**Evidence** Git Budget R012, `mj/docs/codestyle.md`, and the C formatting
request in chat. See [`hcSet`](../hello/hello-cdk/ver-mac/src/dialect.h).

### R002 Multiline compound conditions

**C changes covered here · Source check**

For two or more conditions, put `if (` on its own line, then each condition
on an indented line, with `&&` or `||` trailing after the condition. Put
`) {` on the next line. Use the same layout for compound loop tests.

```c
if (
    c->recentField == F.didCreateScreen &&
    c->didCreateScreen
) {
    c->willCreateTxt = true;
    c->recentField = F.willCreateTxt;
    return dc;
}
```

**Evidence** Chat decision after `9661c09`. Git Budget R059 and
`mj/docs/codestyle.md` describe the related Dialect YAML convention.

### R003 Names and declaration order

**hello-cdk · Source check**

Keep fields, `F` members and their mappings, should functions, and oneliner
entries in ASCII order within their peer groups. Preserve branch order within
a should because the first matching branch returns. Spell out `Screen` in
screen lifecycle identifiers. Follow the established names `didCreateTxt`,
`labelText`, and `hcResetLabelText` for their respective roles.

**Evidence** [Dialect code layout](../AGENTS.md#code-layout), Git Budget
R055–R057, `344a7e4`, `0bb5faf`, and the callback rename in chat.

### R004 Includes, implementation order, and local types

**C source and headers · Source and build check**

Put ordinary `#include` directives at the top of every `.c` and `.h` file,
inside the include guard for a guarded header and before implementation
defines. Sort independent include groups.

An include that emits a single-header implementation belongs after its
`*_IMPLEMENTATION` define, with the required types and declarations already
in scope. Keep explicit implementation includes together after their
defines, even when another header also reaches one of them transitively.
For example, the C test implementation block includes `DialectController.h`,
`dialectStdFun.h`, and `registerOneliners.h` in that order. Inside a
single header, keep an implementation-dependent include after the once
guard when it can re-enter that header. [C tests](../core/test/c/tests.c)

In `hello-cdk`, include `<cdk.h>` directly in `dialect.h` because its
shoulds use `KEY_ESC` and `ERR`. Emit each implementation once per target.
Use explicit `int` and `bool` for scalar locals. The example uses its existing
`var` macro for inferred locals and builds it with Clang's C99 mode.

**Evidence** Git Budget R002 and R093, `9011baf`, `fceab25`, and the
chat decisions on `var`, the unconditional CDK include, and the C include audit.

## Dialect and C value ownership

### R005 File ownership follows the generated ports

**hello-cdk · Source comparison**

Put the context, field map, `hcSet`, should functions, and should and effect
registration helpers in `ver-mac/src/dialect.h`. This header is the handwritten
C counterpart of the generated Swift and Kotlin files. Put the component
singleton, VM and CDK handles, effect bodies, logging, and input loop in
`ver-mac/src/main.c`. For targets already generated from YAML, edit the
authoritative schema and regenerate their configured outputs.

**Evidence** `ea5c0bc`, Git Budget R049 and R054, and the
[Swift](../example/ver-mac/src/dialect.swift) and
[Kotlin](../example/ver-android/app/src/main/kotlin/org/opengamestudio/dialect.kt)
references.

### R006 Integer field IDs

**C Dialect · Source check**

Use named `F.field` references for field access, dispatch, should predicates,
and oneliners. Use integer assignment and equality for `recentField`.
Reserve `0` for no recent field and for an unfiltered callback registration.
Number this example's IDs sequentially from `1` in declaration order. Use
`dialectFString` for readable names in diagnostics. Its string literals
have program lifetime and can be used without deallocation.

**Evidence** `b4c4519`, `9dc0396`, and the chat decision to renumber the
example's IDs together.

### R007 Consumer-owned value types

**C Dialect · Build check**

Keep the `DialectValue` forward declaration and cleanup contract in
`DialectContext.h`. Define the concrete value type in each consumer before
compiling the controller implementation, which passes values by value.
CDK uses booleans, integers, and strings. The C tests also exercise `None`.
Use `dialectStdFun.h` for the shared constructors. Select the needed
`DIALECT_STD_FUN_IMPLEMENTATION_*` macros and emit the bodies with
`DIALECT_STD_FUN_IMPLEMENTATION`.

**Evidence** `fceab25`. See [the C API](../core/c/DialectContext.h),
[constructors](../core/c/dialectStdFun.h), and [C tests](../core/test/c/tests.c).

### R008 String lifetime across the queue

**C consumers with string fields · Source and runtime check**

Copy owned strings when copying a context and when the setter accepts a
value. Release the old field on replacement and free owned strings on
context destruction. A getter returning `dialectValueString` returns an
owned copy, which the caller releases with `dialectValueFree`.
Review all four paths when adding a string field, including the should that
replaces it. A temporary sanitizer run can exercise replacement and release.

**Evidence** `c687242` for `error` and `0bb5faf` for `labelText`.

### R009 One field and one owner per should

**Dialect · Source check**

Keep one should function responsible for each derived field. A matching
branch sets that field and its `F` ID in `recentField`, then returns. When
no branch matches, set the no-field marker at the end. Use a separate
transition for each subsequent field. A should operates on a context copy,
and the controller applies the returned field when its queued item runs.

**Evidence** Git Budget R060, `mj/docs/components-over-platforms.md`, and
the [C controller queue](../core/c/DialectController.h).

### R010 Independent branches and direct registrations

**hello-cdk · Source check**

Give each should branch its complete trigger and state predicates. In
`shouldChangeError`, each branch checks `F.didDestroyScreen` and its own
failure case. In `shouldChangeWillTerminate`, keep screen failure, label
failure, and stopped input as separate branches. Register effects as direct
`{F.field, callback}` entries in `hcRegisterEffects`.

**Evidence** The chat corrections to `shouldChangeError`,
`shouldChangeWillTerminate`, and oneliner construction. See
[`dialect.h`](../hello/hello-cdk/ver-mac/src/dialect.h).

## Terminal lifecycle and presentation

### R011 Publish input from the native loop

**hello-cdk · Source and runtime check**

Keep the blocking `getchCDKObject(ObjOf(vm->label), NULL)` call in `main`
outside the queue drain. Publish each returned integer as `F.inputKey`.
`shouldChangeIsRunning` owns the decision to stop for Escape or `ERR`.
Both entry to the loop and the `do`–`while` condition use `c->isRunning`.

**Evidence** `fceab25`, `b404b66`, and the chat request to bring the
input loop back into `main`. See [`main.c`](../hello/hello-cdk/ver-mac/src/main.c).

### R012 Report actual creation results

**hello-cdk · Runtime check**

`didSetup` starts the launch and screen-creation cascade. The screen effect
reports `didCreateScreen` from its pointer result. Successful screen creation
requests a label, whose effect reports `didCreateTxt` from its pointer result.
Successful label creation starts `isRunning`. Check that either creation
failure skips the input loop and triggers termination.

**Evidence** `0bab7e3`, `9661c09`, and `fceab25`.

### R013 Destroy native objects in dependency order

**hello-cdk · Runtime check**

`isRunning` changing to false triggers `willTerminate`, as do startup
failures through their own branches. When label creation succeeded,
`willTerminate` requests `willDestroyTxt`. Its callback erases and destroys
the label directly, then reports `didDestroyTxt`, which requests screen
cleanup. Without a label, `willTerminate` requests screen cleanup directly.
The screen effect destroys the screen when `didCreateScreen` is true, calls
`endCDK()`, and publishes `didDestroyScreen`.

**Evidence** `096f279`, `b404b66`, and the chat decisions on object-specific
cleanup and successful label creation as the effect's precondition.

### R014 Report errors after terminal restoration

**hello-cdk · Runtime check**

On `didDestroyScreen`, let `shouldChangeError` pick the diagnostic.
Screen initialization failure gets its own message. A screen that existed
without a successful Escape exit gets the label or input error.
`hcReportError` is bound to `F.error` and prints the published string to
stderr. The example returns `EXIT_SUCCESS` after cleanup, including on an
error. Review diagnostic text and exit status as separate outcomes.

**Evidence** `c687242`, `b404b66`, and the chat decisions on a single error
field, direct reporting, and the example's exit status.

### R015 One should owns both label messages

**hello-cdk · Runtime check**

`shouldChangeLabelText` publishes **Hello, World!** after successful label
creation and **Press ESC to quit** after an ordinary key while running.
Check the full predicate, including Escape and `ERR` exclusion and the
`strstr` check for the existing hint. A second ordinary key keeps the hint
without publishing another label update. The `F.labelText` oneliner calls
`hcResetLabelText`, which applies the field through `setCDKLabelMessage`.
Reserve room for the longer message when creating the fixed-width CDK label.

**Evidence** `0bb5faf` and the chat decisions on initial text, repeated
keypresses, and the effect name.

### R016 Preserve blocking input and Escape handling

**hello-cdk · Runtime check**

Hide the text cursor, set the Escape sequence delay to 50 ms, and draw
before waiting for input. The delay governs how long curses waits for more
bytes after an Escape prefix. Idle input can block until a key arrives.
Exercise an arrow key and a standalone Escape when changing input handling.

**Evidence** `f210a13` and the chat study of `getchCDKObject`, keypad mode,
and `set_escdelay`.

### R017 Keep debug logging off the terminal UI

**hello-cdk · Runtime check**

Keep the `hcLogStateChanges` registration commented in the normal launch path.
When enabling it temporarily for investigation, redirect stderr away from the
CDK terminal. The native error effect prints after CDK restores the terminal.
Check the default UI with stdout and stderr attached to the same terminal,
since a separated capture can hide rendering interference.

**Evidence** `5fc7b20` and the observed debug lines appearing among CDK
output after a keypress.

## Build and verification

### R018 Share the step scripts through relative links

**hello-cdk · Source and build check**

Keep the canonical `buildCDK`, `buildMac`, and `runMac` steps in the
repository's [`util/step`](../util/step), with tracked relative links under
the example's `util/step`. Source them from the app wrappers. Preserve the
entry point's physical `SDIR`, the target name, and numbered step output.
Check Git mode `120000` and resolve each link from its destination directory.

**Evidence** `f47531e`, Git Budget R045 and R117, and the shared-step
layout under [`mj/hello`](../../mj/hello).

### R019 Build and run as separate steps

**hello-cdk macOS · Build check**

`util/build-mac` verifies and builds the pinned CDK archive on a cache miss,
then compiles `ver-mac/src/main.c` in C99 mode. It links the
CDK static archive and ncurses into `ver-mac/.build/hello-cdk`.
`util/run-mac` launches that binary in the current terminal. Verify the
dependency step on an empty cache when changing archive or configure logic.

**Evidence** `f47531e`, Git Budget R118, and the chat correction from
`main.cpp` to `main.c`.

### R020 Verify the actual consumer

**Review workflow · Build and runtime check**

Use the closest working counterpart for the file role and event flow.
For C core changes, run `util/run-c-test` and read the passing count.
For CDK changes, build and run the actual example. Check the greeting,
ordinary input, repeated input, Escape, and terminal restoration when
touched by the change. Use temporary stubs for failure conditions that are
hard to produce reliably in the terminal. Record source, build, and runtime
results separately and identify which results came from stubs.

**Evidence** Git Budget R130–R134, `mj/docs/mirror.md`, and the CDK
verification in chat.

### R021 Measure allocation costs before tuning

**C Dialect performance · Measurement**

Count context allocations over a complete cascade and distinguish
first-use queue storage from per-update snapshots. Measure with and without
diagnostic output before changing queue reservation or copy strategy.
Record the host, build mode, and workload with any timing.

**Evidence** Chat benchmark on an Apple M1 with an optimized harness for
the earlier `didSetup → didLaunch` prototype. It measured about 0.18 µs
without logging and 1.57 µs with stderr sent to `/dev/null`. Those figures
describe that earlier two-event workload.

## Reference revisions and verification record

The original CDK counter, Chinese variant, and idle-timeout prototype are
historical references (`a7265f3`, `e4906ee`, `a6e2fd5`, `885fd5e`).
`f210a13` reduced the example to a centered label and Escape exit.
`f47531e` moved the Dialect implementation from `re.c` into
`ver-mac/src/main.c` and archived the old examples in `_tmp`. The current
layout follows `eaf8913`, which removed that temporary archive.
Use the exact revision with [the file-summary guide](file-summary.md) when
studying a historical source file.

### macOS verification on 2026-12-01

The checks used revision `eaf8913`.

- **Source and links** — all three step entries are tracked relative symlinks
  and resolve to the root `util/step` files.
- **Build** — the C core runner reported 9/9 and the CDK `build-mac`
  wrapper built the example.
- **Runtime** — an `xterm-256color` pseudo-terminal showed the greeting and
  full quit hint after ordinary keys. Immediate Escape skipped the hint.
  Both runs exited successfully, restored terminal echo and canonical input,
  and emitted no debug lines on the shared terminal.
