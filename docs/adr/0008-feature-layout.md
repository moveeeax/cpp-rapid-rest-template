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

Dependencies, enforced by `python3 scripts/gates module-deps`:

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
- A new CRUD resource is a new module.
- `docs/module-deps.txt` is gone: the rules replace the list.
- Every file moved. A fork cannot take this as a patch; it has to move its own files the same way. This is a major version.

## Done since the move

- `Module.hpp` is the single entry of a module or core part; the controllers
  list the routes themselves and `app/Endpoints.hpp` is gone (docs/MODULES.md).
- Rules live in `app/` behind a storage interface, with parsed request types,
  in `auth`, `account`, `admin` (users, roles), `content` and `billing`. Plain
  reads and CRUD without rules stay in the controller.
- A module keeps its migrations in `migrations/modules/<name>/` and its tests
  in `tests/modules/<name>/`.
- The frontend of `core/admin` no longer names billing.

## Not done

1. One CMake library per folder. With a single include root it would not stop
   a forbidden include, so the script stays the guard.
2. Repositories built on `CrudBase` still pull `platform/db/Database.hpp` into
   their headers, because the base class is a template over it.
3. Namespaces keep their old names.
