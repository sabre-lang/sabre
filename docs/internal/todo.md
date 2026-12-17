## Todo Items

Here is a basic list of tasks that I would like to implement for Sabre. The immediate tasks are required as-soon-as-possible, whilst the others are marked with their necessaity.

- [ ] Update documentation with more information for the [advanced](../language/advanced/) items since currently empty
- [ ] Allow searching through [builtins](../builtins/index.mdx) and [crates](../crates/index.mdx) documentation sections since currently not available
- [ ] Add `engine` compatibility check from `_crate.jsonc` manifest file. This will ensure correct compatibility between a project and Sabre
- [ ] Implement the completion handler for the language server so that users can see what variables/fields are available
- [ ] Better formatter support needs to be implemented through more rigorous testing to find more corner cases that could occur in user-code
- [ ] Alias internal method calls into bytecode. This would help reduce field lookups, global lookups and improve performance of builtin values
- [x] It would be good for completeness to implement the following execution policies:
    - [x] `::call` / Alias for synchronous function calls
    - [-] `::spawn` / Assigns a custom scheduler context
    - [x] `::defer` / Helper for inline `Operator.dispose`
    - [ ] `::block` / Alias for `::async(...).await()`

### Bugs

- [ ] Formatting fails when `class` declarations use `Self` identifiers
- [ ] Formatting of `match` statements does not put a space before incoming blocks
- [ ] The `Record[T]` utility does not currently allow assignment (eg: types are not equal)
- [ ] Usage of `is` sometimes has invalid warnings for users. Example: `let a? = 0; a is Void;`
- [ ] Boolean logic operators `||` and `&&` do not currently short-circuit values
- [ ] There is an elusive garbage collection segfault due to a dangling reference somewhere

### Backlog

- [ ] Decorator command-line switch (eg: to disable/enable decorators based on a given profile, which could be used to enable profiling/logging dynamically)
- [ ] Simplify continuation-passing style for execution policies in loops. Might need to start with functional methods to handle looped `Future` values
- [ ] Need to investigate a way to both streamline function/machine frame-stack generation so that construction is fast, similar for both and in a small memory footprint as well
- [ ] The current language server implementation has some strange stutters every once in a while. It would be good to document this for addressing these performance issues
- [ ] The current language server implementation does not allow for partial refreshing of the cached documents. This would be a great fix to improve more performance
- [ ] Running `hyperfine "sabre test"` sometimes leads to hangs/runtime blocking. This needs some investigation to see why this occurs (most likely something to do with the scheduler in `sabre::xsio`)
    - Changed from using `$::Unique::Pointer` to `$::Shared::Pointer` in `XSIO::Virtual::Thread` for tasks. This does help but now the same race condition occurs more infrequently
