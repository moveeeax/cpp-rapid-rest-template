# Modules

A module is a directory `src/modules/<name>/`, plus `frontend/src/modules/<name>/`
when it has pages. It never includes another module, and core never includes it.
Core parts (`src/core/<name>/`) describe themselves the same way.

## What a module declares

| Where | What |
| --- | --- |
| `Module.cpp` | a `Platform::Feature`: name, public paths, startup, worker job types |
| `api/`, `app/`, `domain/`, `data/` | HTTP, use cases, types and rules, storage |
| `migrations/modules/<name>/` | its schema; numbers are global |
| `tests/modules/<name>/{unit,integration,api}/` | its tests |
| `frontend/src/modules/<name>/index.tsx` | a `FrontModule`: routes, admin tiles, account link, user card |

`core/admin` is the reference slice for the layers.

## Adding one

1. `src/modules/<name>/Module.{hpp,cpp}`, then one line in `src/app/Features.cpp`.
2. Controllers in `api/`, included from `src/app/Api.hpp`. Controllers stay out of
   `Module.cpp`: the worker links features and must not serve their routes.
3. Paths in `docs/openapi.yaml`.
4. `frontend/src/modules/<name>/index.tsx`, then one line in `frontend/src/app/modules.ts`.

The layer gate lets only `app/Api.hpp` and `app/Features.cpp` name a module.

## Removing one

1. Delete `src/modules/<name>/` and `frontend/src/modules/<name>/`.
2. Remove its lines from `src/app/Features.cpp`, `src/app/Api.hpp` and
   `frontend/src/app/modules.ts`.
3. Delete its paths from `docs/openapi.yaml`, then regenerate
   (`python3 scripts/gates openapi-json`, `npm run gen:api`).
4. Delete `tests/modules/<name>/`, its config keys and chart values.
5. Delete `migrations/modules/<name>/`. A new database then has no tables of the
   module; a database that already ran the files keeps them.
