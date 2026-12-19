# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

Source for the mrgsolve user guide: a Quarto **book** (R code executed via knitr) written by Kyle Baron. Content is `*.qmd` files, one per chapter; chapter order is defined in `_quarto.yml` (`book.chapters`). Not an R package — there are no tests or linters.

## Commands

There is a `Makefile` in the repo root; run `make` to build the book.

- `quarto render` (or `make`) — render all formats (HTML site + PDF) to `docs/`
- `make clean` — delete the contents of `_freeze/` so every chapter re-executes on the next render
- `make site` / `quarto render -t html` — HTML only
- `make book` / `quarto render --to user_guide-pdf` — PDF only (uses the `user_guide-pdf` format from `_extensions` and `preamble.tex`)
- `quarto render event.qmd` — render a single chapter
- `make spelling` — run `_spelling.R`, which spell-checks all `.qmd` files against `WORDLIST` (add accepted words there)

The Makefile's `publish` target references targets/scripts (`render`, `pdfbook`, `build.R`) that don't exist; don't rely on it. The Makefile also prepends RStudio's bundled pandoc to `PATH`.

## Architecture

- **Output dir is `docs/`** (`output-dir` in `_quarto.yml`) and is committed (served as the published site). Rendering rewrites many files there, including `docs/mrgsolve-user-guide.pdf`; expect large diffs.
- **`_freeze/`** is committed; `execute: freeze: auto` means chapters only re-execute when their source changes. Re-rendering with a different mrgsolve version won't update frozen output unless the source changes (delete the chapter's `_freeze` entry to force it).
- **`setup.R`** is sourced by chapters in a hidden chunk (`source("setup.R")`). It loads mrgsolve/dplyr, sets `mrgsolve.soloc = "build"` (compiled model `.so` files land in `build/`), and registers a custom knitr engine, `mread`.
- **`mread` chunk engine**: a chunk written as ```` ```{mread, stem="name"} ```` containing mrgsolve model code is written to `inline/<stem>.cpp` (when `eval=TRUE`) and displayed as C code. `annot=TRUE` prepends a `// inline/<stem>.cpp` comment. The generated `inline/*.cpp` files are then referenced by later R chunks.
- `model/` holds standalone model files used by chapters; `*_files/` dirs hold figure output from rendering; `references.bib` is the bibliography; `styles.css` styles HTML.
- `index.Rmd` and `internals.Rmd` are legacy files not in the book chapter list.
- Chapters use `{#sec-...}` header IDs for cross-references.
