# Modules

This is the only step-by-step procedure for adding and removing a feature.
[CONVENTIONS.md](CONVENTIONS.md) says how to write the code inside each layer,
[EXAMPLES.md](EXAMPLES.md) points at real files to copy.

A module is an optional feature in `src/modules/<name>/`. It may include
`platform/`, `core/users` and itself, never another module, and core never
includes it. There are no generators: copy `src/modules/content/`.

## What a module owns

| Where | What |
| --- | --- |
| `src/modules/<name>/Module.{hpp,cpp}` | a `Platform::Feature` (`src/platform/module/Feature.hpp`): name, public paths, startup, job types, periodic tasks |
| `src/modules/<name>/{api,app,domain,data}/` | HTTP, use cases, types and rules, storage; `emails/` or `jobs/` where needed |
| `frontend/src/modules/<name>/` | `index.tsx` exports a `FrontModule` (`frontend/src/platform/lib/module.ts`): routes, admin tiles, account link, user card. Module-only types go in `lib/` (see billing's `lib/types.ts`) |
| `migrations/modules/<name>/` | its schema |
| `tests/modules/<name>/{unit,integration,api,e2e,fuzz}/` | its tests; fuzz harnesses are declared in `fuzz/fuzz.cmake` |
| `templates/email/<name>/` | its e-mail templates |

`core/admin` shows the layers: `api/`, `app/`, `data/`, `domain/`.

## Adding one

`<name>` is used literally as the folder, the C++ factory function and the
TypeScript export. `remove-module` relies on that.

1. `src/modules/<name>/Module.{hpp,cpp}`: `Platform::Feature <name>()` in
   `namespace Features`. In `src/app/Features.cpp` add the include and, on its
   own line, `<name>(),`.
2. `migrations/modules/<name>/NNN_<slug>.sql`. `NNN` is the next free number
   across all migration folders ([migrations/README.md](../migrations/README.md)).
3. The layers, with controllers named `api/*Controller.hpp`. Include each
   controller from `src/app/Api.hpp`, not from `Module.cpp`: the worker links
   features and must not serve their routes.
4. If the module can be switched off, add `Enabled.hpp` with a
   `<name>.enabled` key and set `.enabled` and `.routes` in `Module.cpp` (see
   `modules/content`). Switched-off routes answer 404 before the handler, so
   handlers do not check. The `routes` gate fails on a controller route that
   `.routes` misses.
5. Each new config key goes into `config/config.json`,
   `config/config.sample.json` and a row in [CONFIG.md](CONFIG.md)
   (`python3 scripts/gates config-sync` checks these). To deploy it, also add
   it to the chart values, ConfigMap or Deployment env under `helm/` and to
   `docker/docker-compose.yml`. The gate does not check that it is there.
6. Routes and schemas in `docs/openapi.yaml`, then
   `python3 scripts/gates openapi-json` and, in `frontend/`, `npm run gen:api`.
7. Routes that need no session go in `public_paths` in `Module.cpp`. If one is
   outside `/api/`, add an nginx location to both `frontend/nginx.conf` and
   `helm/cpp-frontend/templates/configmap.yaml`.
8. `frontend/src/modules/<name>/index.tsx` with `export const <name>`. In
   `frontend/src/app/modules.ts` add
   `import { <name> } from '@/modules/<name>';` and the entry in `modules`.
   Set `name` to the backend feature's name: `GET /api/v1/features` lists the
   switched-off ones, and the frontend hides their routes, links and cards.
9. Tests in `tests/modules/<name>/`. CMake picks them up by folder.
10. Add `<name>` to the matrix of the `module-removal` job in
    `.github/workflows/ci.yml`.
11. Run `python3 scripts/gates`, add a
    [changelog fragment](../changelog.d/README.md) and push.

### A core part

`src/core/<name>/` is for what the template cannot run without. It has the same
layers, and its controllers are included from `src/app/Api.hpp`. If it has
public paths, jobs or startup work, it gets a `Module.{hpp,cpp}` and a line in
`src/app/Features.cpp`. Its tests go in `tests/{unit,integration,api,e2e}/`, its
migrations in `migrations/`. `remove-module` does not handle core parts.

## Removing one

```bash
python3 scripts/gates remove-module <name>
```

It (`scripts/gates/modules.py`):

1. deletes `src/modules/<name>/`, `frontend/src/modules/<name>/`,
   `migrations/modules/<name>/`, `tests/modules/<name>/` and
   `templates/email/<name>/`;
2. removes the module's lines from `src/app/Features.cpp`, `src/app/Api.hpp`
   and `frontend/src/app/modules.ts`;
3. cuts from `docs/openapi.yaml` every path served by its `*Controller.hpp`
   files. Schemas under `components/` stay;
4. regenerates `tests/e2e/openapi.gen.json`.

The rest is by hand.

### Config

`python3 scripts/gates config-sync` lists two kinds of leftovers:

- rows in [CONFIG.md](CONFIG.md) for env vars that nothing reads;
- env lines in `helm/cpp-api/templates/deployment.yaml` and
  `helm/cpp-worker/templates/deployment.yaml`.

It does **not** see these, so search them for the module's name and env vars:

- the module's block in `config/config.json` and `config/config.sample.json`
  (and in `config/config.production.json` or `config/worker.json`, if present);
- the `values*.yaml`, `configmap.yaml` and `secret.yaml` files under `helm/`;
- `docker/docker-compose.yml` and `docker/.env.everything`;
- prose about the module in CONFIG.md and other docs.

### Leftovers of the shipped modules

- `content`: the `/sitemap.xml`, `/posts/` and `/uploads/` locations in
  `frontend/nginx.conf` and `helm/cpp-frontend/templates/configmap.yaml`; the
  upload body cap (`client_max_body_size` in those two files,
  `ingress.proxyBodySize` in `helm/cpp-env`); the `uploads` volume in the API
  and worker Deployments and `storage.local.root` in the API ConfigMap.
  `platform/storage` stays, though no other code calls it.
- `billing`: `helm/cpp-api/templates/secret.yaml` reads
  `.Values.billing.paypal.clientSecret`. Remove that together with the
  `billing` values, or the chart will not render.

### Regenerate and check

```bash
(cd frontend && npm run gen:api)
python3 scripts/gates
```

A new database has no tables of the removed module. A database that already ran
its migrations keeps them.

CI runs `remove-module` for each module in the matrix of the `module-removal`
job in `.github/workflows/ci.yml`, then type-checks, tests and builds what is
left. A new dependency of the base on a module fails there.
