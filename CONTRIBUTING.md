# Contributing

By participating you agree to our [Code of Conduct](CODE_OF_CONDUCT.md). For
security issues, follow [SECURITY.md](SECURITY.md) — don't open a public issue.

## One-time setup

```bash
pipx install pre-commit   # or: pip install --user pre-commit
pre-commit install
```

This wires `.pre-commit-config.yaml` into a git hook. Each commit runs:

- `clang-format` on touched `src/`, `tests/` C/C++ files (`-Werror`-equivalent).
- `shellcheck` on shell scripts.
- Trailing-whitespace / final-newline / merge-conflict-marker / mixed-line-ending guards.
- YAML / JSON parse validation.
- A large-file guard (rejects blobs > 512 KiB).
- `gitleaks` — secret-scanning over the staged diff.
- `gates openapi-drift` — only when a controller's routes or
  `docs/openapi.yaml` is touched. Verifies `(method, path)` tuples match
  on both sides; catches verb-only changes the path-only diff missed.
- `gates lint-openapi` (Spectral) on `docs/openapi.yaml` — best-effort,
  skips if no `npx`/`docker`/`spectral` binary is around.

To force-check everything once (not just touched files):

```bash
pre-commit run --all-files
```

## Development workflow

1. Branch from `master`.
2. Make focused, reviewable commits — ideally one per logical change.
3. Run `make test` locally before pushing (`make test-local NAME='Foo*'`
   is the fast native TDD loop; `make test-rerun` only re-runs the
   already-built image — flake triage, not verification).
4. Open a PR; CI will run build, tests, sanitizers, and linters.
5. Wait for required reviewers (see `CODEOWNERS`).

## Commit messages

Follow [Conventional Commits](https://www.conventionalcommits.org/):

```
type(scope): short summary

Longer body if needed — explain *why*, not *what*.

Closes #123
```

Types: `feat`, `fix`, `refactor`, `perf`, `docs`, `test`, `build`, `ci`,
`chore`. Scope is optional but recommended (e.g. `feat(auth):`, `fix(jobs):`).

## Changelog

`CHANGELOG.md` follows Keep a Changelog. Two ways to record a change — the
fragment is preferred, because it cannot conflict:

- **Fragment (preferred):** add one file `changelog.d/<topic>.<type>.md`,
  where `<topic>` is your branch name or a short slug and `<type>` is one of
  `added` / `changed` / `fixed` / `removed` / `security`. The file holds the
  bullet text as ONE markdown paragraph, WITHOUT the leading `- ` (the
  assembler adds it). Two parallel PRs then touch two different files
  instead of the same `[Unreleased]` lines — the changelog stops being the
  most-conflicted file in every integration. Format details:
  `changelog.d/README.md`. CI validates fragment *format*
  (the `changelog` gate) but never *requires* a
  fragment — PRs with nothing changelog-worthy stay clean.
- **Direct edit (legal):** append under `## [Unreleased]` in `CHANGELOG.md`
  as before. Fine for cross-cutting PRs; expect merge conflicts there.

Fragments are folded into `[Unreleased]` (and deleted) at release time by
`python3 scripts/gates release`, or any time by
`python3 scripts/gates assemble`.

## Code style

- C++20. Templates and small leaf code in `.hpp`, other bodies in a paired
  `.cpp` under `src/`. Layer rules: `docs/adr/0008-feature-layout.md`;
  adding or removing a feature: `docs/MODULES.md`.
- `clang-format` (`.clang-format` in repo) is enforced by CI — run locally
  before pushing.
- `clang-tidy` config in `.clang-tidy` — new code should not regress the lint
  baseline (see the `clang-tidy` CI job).
- Prefer `std::` containers and smart pointers; raw `new`/`delete` is a red
  flag that needs a justification comment.
- Thread-safety: document which entities are thread-safe and which aren't.

## Tests

- New code comes with tests. A module's tests live in
  `tests/modules/<name>/`, the rest in `tests/`, each split into buckets by
  directory.
- Integration tests (need Postgres/Redis) go in an `integration/` folder and
  skip themselves (`GTEST_SKIP`) when Postgres/Redis aren't reachable.
- Failing a new test is a blocker; flaky tests must be either fixed, marked
  `DISABLED_`, or filed as an issue.
- Coverage floor (`COVERAGE_MIN` in the Makefile) is a ratchet: it only goes
  up. When real coverage climbs, bump the floor to (actual − 3–5 pp) in the
  same PR. Never lower it to make a PR pass.

## Security

- Never commit secrets. `config/*.json` must use `${VAR}` placeholders.
- Anything touching `src/platform/security/` requires review by the security team
  (see `CODEOWNERS`).
- Report vulnerabilities privately per `SECURITY.md`.

## Pull requests

The PR template covers:

- **What** — one-sentence description.
- **Why** — motivation / linked ticket.
- **How** — design notes only if non-obvious.
- **Tests** — which tests cover the change.
- **Breaking changes** — list them explicitly (config keys, API routes,
  response shapes).

## CI pipeline

CI lives in `.github/workflows/` (GitHub Actions): build + tests, gitleaks,
shellcheck, clang-format/clang-tidy, ASan+UBSan and TSan sanitizer builds, a
runtime-smoke image check, helm-render, frontend checks, `module-removal`, and
the repository gates (`python3 scripts/gates`). (Spectral OpenAPI lint
runs via pre-commit / `make lint-openapi`, not in CI.) Release images are
Trivy-scanned and emit SBOM + provenance (`release.yml`).

When you change a CI gate, update the gate list in `CLAUDE.md` in the same PR.

## Release

Semver, tagged on `master`. The release version lives in more places than
one edit can reach by hand (that is how three releases shipped with a stale
`project(VERSION …)`), so use the script:

1. `python3 scripts/gates release <ver>` — validates semver + monotonicity, then:
   folds any `changelog.d/` fragments into `## [Unreleased]`
   (deleting the consumed fragments), retitles that
   section to `## [<ver>] — YYYY-MM-DD` keeping a fresh empty
   `## [Unreleased]` on top (a heading you already retitled by hand is
   accepted too; an empty `[Unreleased]` with no fragments aborts — write
   the notes first), and bumps every remaining version point in one command:
   `CMakeLists.txt project(VERSION …)`, the 9 image-tag pins in
   `helm/cpp-env/values{,-demo,-stage}.yaml`, and the 4 `Chart.yaml`
   `appVersion` fields. It re-runs the `versions` gate (which
   covers all of those in CI) and prints the diff. It commits nothing; the
   changelog *content* stays human-written — the script only moves it.
2. Review `git diff`, then commit changelog + fragment deletions + bumps as
   ONE commit: `chore(release): <ver> — <one-line summary>`.
3. After it lands on `master`, `git tag v<ver> && git push origin v<ver>`.
   A tag matching `v*.*.*` triggers `.github/workflows/release.yml`, which
   builds the app, worker and frontend images, pushes them to
   `ghcr.io/<owner>/<repo>` (and `-worker` / `-frontend`) with the
   **unprefixed** version as the tag, and publishes a GitHub Release seeded
   from auto-generated commit notes.

`vcpkg.json`'s `version` is deliberately NOT part of a release — the
Dockerfile keys the dependency-install layer on that manifest.
