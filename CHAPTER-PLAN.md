# Planned chapters

Ideas for new user guide chapters on topics where a feature is hard to
learn about or it is hard to see how the pieces fit together. Compiled
2026-12-19 by comparing the guide's headings (and a keyword search of the
`.qmd` files) with the exports, NEWS and help topics in the m4solve source
(version 2.1.0.9000). Mark an item done when its chapter is written.

Status key: [ ] not started, [~] in progress, [x] done

## Done

- [x] **The model environment** (`environment.qmd`): `$ENV`, `env_*()`
  functions, sharing between model and output, `mrgx::get()` / `assign()`.
  - Open upstream issue: metrumresearchgroup/mrgsolve#1427 (`env_update()`
    and `env_ls()` for `mrgsims`). Revisit the chapter's `env_update()`
    callout if that is fixed.

- [x] **Model lifecycle** (`lifecycle.qmd`, an appendix): the
  `mread()` pipeline, generated C++, `soloc` files, what does / doesn't need a
  rebuild, `mread_cache()`, `loadso()` and other R processes.
  - Follow-ups: add one-line cross-references from `read-write.qmd`,
    `sequence.qmd` and the compile entries in `q-and-a.qmd`; the parallel /
    `future::multisession` advice is described, not tested (see chapter 3).

## Priority

- [ ] **1. Solvers and tolerances: choosing and diagnosing.** `solver()` and
  the new `tsit` / `vern` solvers are not mentioned anywhere in the guide;
  `components.qmd` covers `atol`, `rtol`, `maxsteps`, `hmax` and custom
  tolerances as separate settings. Cover: when to use each solver; what a
  stiff-model failure looks like and what to do; how tolerances, `maxsteps`
  and `hmin` interact; checking a result for accuracy.

- [ ] **2. Fast simulation and the `mrgsim` family.** `mrgsim_q`, `qsim`,
  `mrgsim_e`, `mrgsim_ei`, `mrgsim_d`, `mrgsim_df`, `mrgsim_variants` are not
  documented as a set. Decision guide: inputs, returns, speed, what each
  gives up. Also `simargs()`, `tscale`, `digits`, `mindt`, `request` / `Req`,
  and `mhash()` for checking two runs used the same model.

- [ ] **3. Many simulations: reproducibility and parallel.** No coverage of
  seeds or `mcRNG` in the guide. Cover `set.seed` vs the RNG used in the
  model; `ETA` / `EPS` re-simulation (partly in `topics.qmd`); splitting
  `idata` over workers with `future` / `parallel`; how the model environment
  behaves across workers (NOT yet tested, must be verified).

- [ ] **5. Parameter and data flow: who wins.** `topics.qmd` has a parameter
  update hierarchy. Fuller picture of how a value reaches the model:
  `$PARAM` default, `update()` / `param()`, `idata`, `data` columns, events,
  `$MAIN` assignments, `$ENV`; and how `carry_out` / `recover` move values to
  output. One precedence table with a worked example per row. Also
  `param_tags` (not in the guide).

## Candidates for later

- [ ] **Library models (`modlib`) and `inventory()`.** Used for examples but
  not presented as a topic.
- [ ] **Event record semantics.** `EVID` 2-4, `rate = -1` / `-2`, `ss`
  values, `evtools` beyond `mtime`; gather in one place.
- [ ] **Moving models between tools.** `mwrite_yaml`, `mread_yaml`,
  `yaml_to_cpp`, `mread_file`, NONMEM conversion; some already in
  `read-write.qmd`.
- [ ] **Debugging a model.** `debug`, `verbose`, `see()`, `blocks()`, the
  `audit` option, common error messages ("when it goes wrong").

## Notes

- Test every example against the installed development build; render with
  `quarto render <file>.qmd --to html` and check the executed output.
- New chapters go in `_quarto.yml` (`book.chapters`) next to related ones.
