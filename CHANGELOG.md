# Changelog

## 0.3.0

### Distribution

- Rename ASC Redux to ASCent and the repository to `ascent-lang`.
- Retain `ascc`, the `.asc` extension, and the unchanged v0.2 language semantics. Preserve historical ASC material.
- Rebrand the documentation, artwork, and VS Code extension (now `editors/vscode-ascent/`); keep the extension’s internal `asc` language ID.

### Compiler

- Update help, version output, and generated LLVM IR to the new ASCentRTE symbols.
- Link the CPU backend with `libascentrte_cpu.a`.

### ASCentRTE

- Rename the runtime header and implementation to `ascentrte.h` and `ascentrte.c`, the public C API prefix to `ascentrte_`, and its constants to `ASCENTRTE_`.
- Embed version 0.3.0. Query the linked runtime with `ascentrte_version()`.
- Update direct runtime tests and runtime diagnostics. This release breaks compatibility with previous runtime libraries and C callers; rebuild existing native programs.

## 0.2.1

### Compiler

- Report ASC source errors with 1-based line and column numbers, a source excerpt, and a caret.

## 0.2.0

### Distribution

- Keep `VERSION` as the distribution version and use one `v<version>` Git tag per distribution release in the shared repository.
- Advance the language specification to v0.2. Add `do` after the range or condition in every scalar and responder `for` and `while` loop when migrating existing source.

### Compiler

- Reserve `do` and require it at the end of every `for` and `while` header.
- Support fixed-shape scalar and parallel array arguments on the CPU target, including value snapshots, element-wise integer-to-real conversion, and `var` aliases.
- Read `src/compiler/VERSION` for the compiler version and report the distribution, compiler, and CPU runtime source versions separately in `ascc --version`.

### RTE

- Rebuild the CPU runtime with embedded version `0.2.0`.
- Use `src/runtime/VERSION` for `make version` and embed it in the runtime library for `asc_runtime_version()`.

## 0.1.2

- Insert one space between successive arguments in scalar `write` and `writeln` calls.
- Move the adapted historical tests into `tests/legacy` and include them in the default conformance run.

## 0.1.1

- Expand `ascc --version` to report the language specification, CPU runtime source version, and Clang detected on PATH.


## 0.1.0

- Establish the initial ASC Redux CPU compiler and runtime baseline.
- Report the shared release version through `ascc --version` and the runtime version interfaces.
