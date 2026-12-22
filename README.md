# ASCent
ASCent is a modern associative, data-parallel programming language derived from the original ASC language.

## Use `ascc` from any directory

Add the checkout's `bin/` directory to your shell's PATH. For example, if
you cloned the repository into `~/src/ascent-lang`, add this to `~/.zshrc`
or `~/.bashrc`:

```sh
export PATH="$HOME/src/ascent-lang/bin:$PATH"
```

The `ascc` entry point uses the first `python3` on your PATH and requires
Python 3.10 or later. With a compatible Python active, run `ascc --help`.

Native compilation requires `make` and `clang`. The compiler builds
ASCentRTE for the CPU as needed and links it automatically.

## Repository layout

| Path | Contents |
|---|---|
| `bin/ascc` | Compiler entry point |
| `src/compiler/` | Compiler source |
| `src/runtime/` | ASCentRTE source and direct C tests |
| `docs/` | ASCent language specification and architecture documentation |
| `editors/vscode-ascent/` | ASCent Language Support for Visual Studio Code |
| `assets/` | ASCent logo and responder-grid icons |
| `tests/` | ASCent language conformance suite |
| `tests/legacy/` | ASCent examples adapted from the original ASC test suite |
| `archive/` | Historical ASC material |

The legacy examples use the current `procedure main()` entry syntax
and explicit declarations for block-bound row selectors. The conformance
suite includes them in the default test run.

## Check the version

`bin/ascc -v` and `bin/ascc --version` report the distribution, compiler,
language specification, and ASCentRTE CPU source versions, plus the Clang
detected on PATH. They run without a source file. Running `bin/ascc` by itself
reports `ascc: error: no input files`.
`make --no-print-directory -C src/runtime version` prints the runtime source
version without building it. C and C++ callers can include `ascentrte.h` and
call `ascentrte_version()` to query the ASCentRTE version embedded in the linked library.

## Versioning and releases

| Version | Source |
|---|---|
| ASCent distribution | `VERSION` |
| ASCent compiler | `src/compiler/VERSION` |
| ASCentRTE | `src/runtime/VERSION` |
| ASCent language specification | [ASCent Language Specification v0.2](docs/ASCent-Language-Specification-v0.2.md) |

The compiler and ASCentRTE follow semantic versioning independently. The ASCentRTE
version applies to all runtime backends. Distribution 0.3.0 includes
compiler 0.3.0, ASCentRTE 0.3.0, and language specification v0.2.
The ASCentRTE 0.3.0 API and archive names are incompatible with older releases.
Rebuild native programs and update direct C/C++ callers to the new header and symbols.

ASCent uses one repository and one Git tag per distribution release.
The tag is `v` followed by the root `VERSION` (for example, `v0.2.0`). The
tagged commit records the included component versions in their version files.
Group changes by component under the distribution release in `CHANGELOG.md`.

## Dump an AST

Run the compiler front end with Python 3.10 or later. If your default
`python3` is older, use a versioned executable such as `python3.14`.

```sh
python3 src/compiler/ascc.py --dump-ast src/compiler/example.asc
```

An ASCent v0.2 program starts execution in `procedure main()`, whose body
ends with `endprocedure;`. Use `--check` in place of `--dump-ast` to
check the source without printing the AST.

## Build and test the CPU runtime

```sh
make -C src/runtime clean
make -C src/runtime
make -C src/runtime test
```

The build puts `libascentrte_cpu.a` and its object file in `src/runtime/lib/`. The public
header is `src/runtime/include/ascentrte.h`, and the C test executables are built directly
in `src/runtime/`. The test target runs the direct C runtime checks and reports
each result. Terminal output uses color unless `NO_COLOR` is set.

To compile the ASCent example directly, run:

```sh
bin/ascc --target=cpu \
  -o /tmp/asc-search.ll --exe /tmp/asc-search tests/run/cpu_search.asc
/tmp/asc-search
```

The CPU backend supports scalar programs and programs with multiple
associations sharing a pool of 1,024 rows. Native lowering includes scalar
arrays, procedure calls, masked expressions, responder selection and iteration,
value and index reductions, and scalar and collective stream I/O.

## Test the compiler and language

| Command from the repository root | What it checks |
|---|---|
| `make -C tests PYTHON=python3.14 test` | Runs the full native conformance suite, including the adapted historical programs, and checks compiler and runtime diagnostics. |
| `make -C tests PYTHON=python3.14 legacy-test` | Compiles and runs the adapted historical programs and compares their output against the fixtures. |
| `make -C tests PYTHON=python3.14 frontend-test` | Checks syntax and semantics through the compiler's `--check` mode. |

The commands report each case and show totals by category. Set
`NO_COLOR=1` for plain output. See the [test suite guide](tests/README.md)
for fixture conventions and coverage.
