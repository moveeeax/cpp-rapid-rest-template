# ADR 0008: Lay the code out by feature, in four roots

Status: Accepted (2026-12-30). Amends 0003 and 0007.

## Context

`src/` was grouped by kind of file: every controller in `api/`, every
repository in `repositories/`, every struct in `domain/`, every e-mail in
`email/`. One feature (API keys) lived in four or five directories, a feature
could not be removed without editing shared folders, and the dependency gate
was a list of 64 directory edges that only recorded what already existed.

## Decision

`src/` has four roots:

```text
platform/     technical code: http, db, cache, jobs, mail, storage, security,
              config, observability, utils. Knows no user and no feature.
core/         what the template cannot run without
  users/        User, Role, their repositories, account e-mails (shared by the three below)
  auth/         sign-in, registration, password reset
  account/      own profile, API keys
  admin/        users, roles, audit, job queues
modules/      optional features, one folder each: content, billing
app/          composition: main, worker, route registry, start-up
```

Inside `core/<name>` and `modules/<name>` the folders are `api/` (HTTP),
`domain/` (types and rules), `data/` (SQL), and `emails/` or `jobs/` where
needed. The frontend repeats the four roots under `frontend/src/`.

Dependencies, enforced by `scripts/check-module-deps.sh`:

| From | May include |
|---|---|
| `app` | anything |
| `modules/<name>` | `platform`, `core/users`, itself |
| `core/<name>` | `platform`, `core/users`, itself |
| `core/users` | `platform`, itself |
| `platform` | `platform` |

Directories of one layer must not include each other in a ring, and
`platform/utils` includes only itself.

## Consequences

- A module's switch lives in the module (`modules/<name>/Enabled.hpp`), not in
  a shared header.
- A new CRUD resource is a new module (`scripts/new-resource.sh`).
- `docs/module-deps.txt` is gone: the rules replace the list.
- Every file moved. A fork cannot take this through `scripts/sync-upstream.sh`
  as a patch; it has to move its own files the same way. This is a major version.

## Not done by the move

The move changes no behaviour, so these stay for later:

1. `Module.hpp` as the single entry of a module (routes, jobs, schedules,
   permissions); routes are still registered by `app/Api.hpp` and
   `app/Endpoints.hpp`.
2. A use-case layer (`app/` inside a feature), typed request bodies and a
   storage interface, so that rules can be tested without HTTP and a database.
3. Migrations and tests inside their module; both are still in `migrations/`
   and `tests/`.
4. One CMake library per folder. With a single include root it would not stop
   a forbidden include, so the script stays the guard.
5. `core/admin` still shows billing on the user page of the frontend.
6. Namespaces keep their old names.
