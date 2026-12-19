---
name: cleanup
description: Format and proofread the user guide's .qmd files without changing content. Wraps prose to 80 characters, cleans up spacing, and fixes typos and punctuation. Use when asked to clean up, tidy, format, or proofread a chapter or all chapters.
argument-hint: "[file.qmd | all]"
---

# cleanup

Mechanical cleanup of `.qmd` files in this repo. **Do not add content, remove
content, reword, or wordsmith.** If a sentence reads awkwardly but is correct,
leave it alone. If you think something deserves a rewrite, mention it in the
final report; don't change it.

## Scope

- Argument is a file name (e.g. `event.qmd`) or `all`.
- `all` means every `*.qmd` in the repo root listed in `_quarto.yml`
  (`book.chapters`). If no argument is given, ask which file.
- Only edit `.qmd` files. Never touch `docs/`, `_freeze/`, `inline/`,
  `model/`, `.Rmd` files, or `WORDLIST` (see Typos).

## What to do

### 1. Wrap prose at 80 characters

- Re-wrap paragraphs and list items so no line exceeds 80 characters. Break at
  word boundaries. Indent list continuation lines to align with the item text.
- Don't re-wrap or break:
  - fenced code chunks (`` ``` ``), including chunk options (`#|` lines)
  - the YAML header
  - tables
  - headings (keep on one line, including `{#sec-...}` IDs)
  - lines containing only a link, image, or cross-reference (`@sec-...`)
  - HTML blocks and `:::` div fences
  - inline code spans, link targets, and URLs (never split them across lines)
- A line that can't be shortened without breaking one of the above may stay
  over 80.
- Markdown semantics must not change. Be careful not to start a line with
  `-`, `+`, `*`, `#`, `>`, or `1.` when wrapping, since that would turn it
  into a list, heading, or quote.
- Never let a wrapped line start with `(@`, as in `(@sec-...)`. Pandoc reads a
  line that starts with `(@` as an example-list item and renders the
  cross-reference as a bare number (e.g. `(2)`). Keep the cross-reference on
  the same line as the word before it.
- Preserve hard line breaks (trailing `\` or two trailing spaces) and any
  intentional one-sentence-per-line structure inside lists or divs.

### 2. Spacing

- Remove trailing whitespace.
- Collapse multiple blank lines to one.
- One blank line before and after headings, fenced chunks, lists, and tables.
- A single space after sentence-ending punctuation (no double spaces).
- Files end with exactly one newline.
- Make list markers and indentation consistent within a file (match what the
  file mostly uses).
- Don't change spacing inside code chunks.

### 3. Typos and punctuation

- Fix clear misspellings and doubled words ("the the") in prose.
- Fix punctuation errors: missing or extra commas that are unambiguous
  mistakes, missing end punctuation, mismatched quotes or parentheses, stray
  punctuation. Don't impose style preferences (e.g. the Oxford comma) unless
  the file is inconsistent, in which case follow the file's dominant usage.
- Use `make spelling` (runs `_spelling.R` against `WORDLIST`) as a guide. Its
  flagged words include function names, packages, and jargon; those are not
  typos. Don't edit `WORDLIST`; list proposed additions in the report.
- Only fix typos in prose and comments. Don't change identifiers, function
  names, or code (including in code comments unless it's plainly a typo in
  the comment text). The only code change allowed is in section 4.

### 4. Pipeline calls need parentheses

This is the one exception to "don't change code". In R code chunks (and inline
R code in prose), a function called with no arguments in a pipeline must have
`()`. For example, `mod %>% obsonly %>% mrgsim` becomes
`mod %>% obsonly() %>% mrgsim()`.

- Applies to `%>%` and `|>` pipelines, including the last step.
- Only add `()` to bare function names that are being called as pipeline
  steps. Don't touch names used as arguments or values (e.g.
  `lapply(x, mean)`), or anything that already has parentheses.
- Change nothing else in the chunk: no spacing, reordering, or other edits.
- Skip `mread` and `c`/`cpp` chunks; they hold model code, not R.
- List each change in the report (`file:line: old -> new`).

### 5. Sentence case headings

Section titles (headings at every level) use sentence case: capitalize only the
first word and proper nouns or names that are always capitalized (e.g.
mrgsolve is lower case; `NONMEM`, `R`, `C++`, `Monday` keep their case).

- Change only the capitalization of the heading text. Don't reword, and leave
  the `{#sec-...}` ID untouched.
- Leave text in backticks (code spans) as written.
- Leave acronyms and initialisms (e.g. `ODE`, `PK`, `PKPD`) in capitals.
- This overrides the "don't reword" rule only for capitalization; if a heading
  is ambiguous (a name you're unsure of), leave it and mention it in the
  report.
- List each change in the report (`old -> new`).

## Process

1. Read the file(s) fully before editing.
2. Make edits with Edit (or Write for a full re-wrap of a file). Re-check
   afterward that code chunks are byte-for-byte unchanged, apart from the
   pipeline `()` fixes in section 4: `git diff -U0 <file>` should show changes
   only in prose, whitespace, and those fixes.
3. Don't render or commit unless asked. (Rendering rewrites `docs/`.)

## Report

End with a short summary per file: roughly how many lines were re-wrapped,
typos or punctuation fixes (list each as `old -> new`), and anything you
noticed but deliberately left alone (awkward wording, possible factual
issues, suggested `WORDLIST` additions).
