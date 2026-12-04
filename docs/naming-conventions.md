# Naming conventions

How functions get renamed from their `func_<RAM>_<ROM>` placeholders, and how to tell where a name came from.

## The marker line

A renamed function keeps its original placeholder in a comment directly above the definition:

```c
// US func_80007410_8010
void EnqueueCallback(void *arg0) {
```

The marker line can also say where the name came from and how sure it is:

```c
// US func_800C7924_D68D4 (src: GUESS, high)
// EU func_800C7954_D7434
s16 CreateExplosionChunk(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u16 arg5, Gfx *arg6, u8 arg7) {
```

The optional second line gives the same function's addresses in the EU build, in the same `func_<RAM>_<ROM>`
form, so it can be found in a PAL ROM too.

Sources:

- `EXE`: the game itself states the name, either in a debug string that prints it or in a table that pairs the
  function with the name.
- `TRACE`: runtime evidence from the recompilation port, such as which input or game context runs the function.
- `GUESS`: chosen by reading the code. A string that only implies what the function does (a message it prints,
  a file it parses) makes the guess stronger, but the name is still `GUESS`.

Confidence: `high`, `medium` or `low`.

A marker line without a tag is a name given before this convention, and is treated as reviewed.

## Automatic names from runtime tracing

Names produced automatically from runtime traces use the form `<ActionOrContext>_<Role>_<RAM>_<ROM>`, where
`Role` is one of `Handler`, `Helper` or `PerFrame`. They are always tagged `(src: TRACE, low)`.

These are placeholders that read better than `func_...`, not final names. When one is replaced by a reviewed
name, the marker line stays and only its tag is updated.

## Variables, types and enums

A renamed global, struct field, type or enum member keeps its old name at the end of its declaration line, with
the same tags as a function:

```c
extern u16 queuedDialogueId; // (US D_80034480_35080) (src: GUESS, high)
```

The old name is the US placeholder. The EU build uses the same placeholder names, so there is no separate EU
marker. When the line already has a comment, the marker is added at the end of it. Members of a newly added enum
have no old name and are marked `// new (src: GUESS, high)` instead.

## Style

- Game functions: PascalCase, verb first, for example `CreateExplosionChunk`, `ParseMissionFile`.
- Library (libultra) functions keep the SDK's spelling.

## Finding or reverting a group

The tags make each group easy to list:

```sh
grep -rn "src: TRACE, low" src
grep -rn "src: GUESS, medium" src
grep -rn "src: EXE" src
```
