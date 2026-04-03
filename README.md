# uniform-length-lines

A small **POSIX C** utility that scans text and prints lines where **every word has the same length** (counting only alphabetic characters). When you pass **multiple files**, each file is handled by its **own child process**; the parent **waits** for all children and prints an aggregate summary.

Originally developed as coursework in Operating Systems (processes and IPC basics); kept here as a public sample of **systems programming** and **parallel process design**.

## What it demonstrates

- **`fork` / `wait`** — one worker process per input file; exit status used to return per-file match counts to the parent  
- **File I/O and stdin** — with no arguments, reads from **standard input** in-process  
- **String tokenization** — words split on spaces, tabs, and newlines; length ignores non-letters  
- **C toolchain** — `gcc`, `make`, modular `.c` / `.h` layout  

## Requirements

- **GCC** and a **Unix-like** environment (Linux, macOS, or **WSL** on Windows)  
- Standard POSIX headers: `unistd.h`, `sys/wait.h`, etc.  

## Build

```bash
make
```

Produces the binary **`uniform-length`** (see `Makefile`).

```bash
make clean   # remove build artifacts
```

## Usage

**Standard input** (single “logical” source, no child fork for file workers beyond the simple path in `main`):

```bash
./uniform-length < tests/simple-tests.txt
```

**One or more files** (each file processed in a separate child process):

```bash
./uniform-length tests/simple-tests.txt tests/one-line-test.txt
```

**Output format** (per matching line):

```text
<filename>:    <line-number>: Length <word-length>: <line text>
```

After all children finish:

```text
<n> children finished. Total <m> lines found
```

## Repository name on GitHub

For a clear, searchable repo name when you publish this as your own project, use something like:

**`uniform-length-lines`**

(You can rename the folder or set this as the repository name when you create the repo on GitHub; the two do not have to match exactly.)

## Project layout

| Path | Role |
|------|------|
| `main.c` | CLI, `fork` / `wait`, aggregation |
| `uniform_length_lines.c` / `.h` | Line parsing, uniform-length detection, printing |
| `Makefile` | Build `uniform-length` |
| `tests/` | Sample inputs for manual or automated checks |

## Course context

Based on an **Operating Systems** assignment (Kinneret College, 5784 / 2023–2024). The implementation and structure here are suitable to showcase **OS fundamentals** (processes, synchronization via `wait`) in applications or internship interviews.

---

If you still use **GitHub Classroom** for submission, you can keep the `.github/` classroom workflows in a private branch and use a **clean public default branch** with only this README and source for recruiters.
