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
s16 CreateExplosionChunk(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u16 arg5, Gfx *arg6, u8 arg7) {
```

Sources:

- `EXE`: the game itself states the name, through a debug string or a table that pairs it with a name.
- `TRACE`: runtime evidence from the recompilation port, such as which input or game context runs the function.
- `GUESS`: chosen by reading the code.

Confidence: `high`, `medium` or `low`.

A marker line without a tag is a name given before this convention, and is treated as reviewed.

## Automatic names from runtime tracing

Names produced automatically from runtime traces use the form `<ActionOrContext>_<Role>_<RAM>_<ROM>`, where
`Role` is one of `Handler`, `Helper` or `PerFrame`. They are always tagged `(src: TRACE, low)`.

These are placeholders that read better than `func_...`, not final names. When one is replaced by a reviewed
name, the marker line stays and only its tag is updated.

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
