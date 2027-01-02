# 🧩 Sub-pipeline orchestration

A single `.microCI.yml` describes one pipeline. Sometimes you want a pipeline to
be made of other pipelines: a parent that runs a `lib` pipeline, then an `app`
pipeline, then a `deploy` pipeline — each one a normal, standalone microCI
project with its own `.microCI.yml`, `src/`, tests, and so on.

The top-level `subpipelines:` key lets a pipeline orchestrate other pipelines.
Each entry points at a directory that contains its own `.microCI.yml`; running
the parent generates a script that walks into each directory in turn, runs that
project's pipeline, and reports the result.

This is the composition mechanism for multi-project repositories: keep each
project's pipeline independent and readable, and let a parent compose them.

## Usage

Replace the `steps:` block of your `.microCI.yml` with a `subpipelines:` block:

```yaml
subpipelines:
  - dir: lib
  - dir: app
    params: -O only_smoke_tests
  - dir: deploy
```

Running the parent is unchanged:

```bash
microCI | bash
```

The generated script runs the three sub-pipelines **sequentially**, in the order
they are listed, and the parent fails as soon as any of them fails.

## Mutual exclusion with `steps:`

A pipeline is **either** a list of steps **or** a list of sub-pipelines — never
both. If a `.microCI.yml` contains both `subpipelines:` and `steps:`,
microCI reports an invalid-configuration error and stops. This keeps the two
modes unambiguous: a pipeline with `subpipelines:` is an orchestrator and runs
no steps of its own.

## The `dir` and `params` properties

| Property | Required | Description |
| -------- | -------- | ----------- |
| `dir`    | **yes**  | Path to the sub-pipeline's directory. Relative paths are resolved from the directory the parent pipeline is run from. |
| `params` | no       | Command-line arguments passed verbatim to the sub-pipeline's `microCI` invocation, e.g. `-O only_smoke_tests`. |

`dir` is the only required property. `params` is optional; when present it is
inserted into the generated `microCI <params> | bash` call for that entry.

## Runtime semantics

For each entry, the generated script:

1. Prints an "opening stub" banner: a heavy top border, the line
   `┃ >>> Entering 'lib'`, and a `┇` continuation marker, surrounded by blank
   lines. The border width matches the microCI banner.
2. `pushd`s into the sub-pipeline directory.
3. Runs `microCI <params> | bash` there, where `microCI` is resolved from the
   **`PATH`** of the machine executing the script.
4. `popd`s back to the original directory.
5. Appends the sub-pipeline's `.microCI.log` to the parent's `.microCI.log`
   (see [Log aggregation](#log-aggregation)).
6. If the sub-pipeline exited non-zero, prints an error and **fails the parent
   with that same exit code**. Otherwise it prints a "closing stub" banner
   (`┇`, `┃ <<< Left 'lib'`, heavy bottom border) and continues to the next
   entry.

Because each sub-pipeline is a full microCI run, it gets its own `.microCI.log`,
its own banner, and its own generated script — exactly as if you had run it
directly.

### The `microCI` binary must be on `PATH`

The orchestrator invokes the sub-pipelines through the `microCI` command found on
`PATH` at **runtime**, not through the binary that generated the parent script.
Make sure `microCI` is installed and available on `PATH` in whatever environment
executes the generated script (your shell, a CI runner, a container).

## Fail-fast, sequential execution

Sub-pipelines run one after another, in YAML order. There is no parallelism and
no per-entry "continue on error": the **first** sub-pipeline that fails stops
the whole parent, and the parent exits with that sub-pipeline's exit code. This
makes a broken dependency fail the build immediately, before later stages run
against a stale artifact.

## Log aggregation

Each sub-pipeline writes its own `.microCI.log` inside its directory. After each
sub-pipeline finishes, the parent appends that log to its own top-level
`.microCI.log`, separated by a header line:

```text
========== Sub-pipeline log: lib ==========
```

The sub-pipeline's log is appended **even if it failed**, so the parent log
always captures what went wrong. The parent's `.microCI.log` therefore contains
the full history of the run: the parent's own markers plus every sub-pipeline's
output, in order.

## Nesting

Sub-pipelines can themselves be orchestrators. A sub-pipeline's `.microCI.yml`
may contain its own `subpipelines:` block, and the recursion works the same way
at every level: the parent runs the child's generated orchestrator, which runs
the grandchild's pipeline, and so on. Logs bubble up level by level — a
grandchild's log is appended to the child's `.microCI.log`, which is appended to
the parent's `.microCI.log`.

> **Warning:** cyclic references (a sub-pipeline that, directly or
> transitively, includes its own parent) are **not** detected and will loop.
> Keep the sub-pipeline graph acyclic.

## Validation at generation time

microCI validates every `dir` when it generates the parent script, so mistakes
surface immediately rather than at run time. Generation fails with a clear error
if:

* `subpipelines:` is not a non-empty list;
* an entry is missing a non-empty `dir`;
* `params` is not a single-line string;
* the `dir` does not exist, is not a directory, or does not contain a
  `.microCI.yml`.

## Example

A parent that builds a library, runs its tests, and then builds an app against
it:

```text
repo/
├── .microCI.yml        # this orchestrator
├── lib/
│   └── .microCI.yml    # builds and tests the library
└── app/
    └── .microCI.yml    # builds the app
```

```yaml
subpipelines:
  - dir: lib
  - dir: app
    params: -O only_release
```

`microCI | bash` in `repo/` runs the `lib` pipeline first, then the `app`
pipeline (with `-O only_release`), failing the whole run if either fails.

## Limitations

* **No per-entry error tolerance.** A failing sub-pipeline fails the parent;
  there is no `continue-on-error` per entry.
* **No parallelism.** Sub-pipelines run sequentially, in order.
* **No cycle detection.** Cyclic `subpipelines:` graphs loop forever.
* **Step-filtering flags are inert.** Passing `-N`, `-O`, `-x`, or `-s` to the
  parent does not filter the sub-pipelines; those flags apply to steps inside a
  pipeline, and an orchestrator has none of its own. (They still work on each
  sub-pipeline via `params`.)
* **`microCI` must be on `PATH`.** The orchestrator resolves sub-pipelines
  through the `microCI` command available at runtime.