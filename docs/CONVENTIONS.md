# Conventions

How to write the code in each layer, with the real files that already do it.
The steps for adding or removing a feature are in [MODULES.md](MODULES.md).

A field name lives in several places (SQL, `from_row`, `to_json`, the OpenAPI
schema, the generated TS types, the page) and some of them drift **silently**:
the build stays green. Keep them in step and run the gates.

---

## 1. Migration

A module's files go to `migrations/modules/<name>/`, core ones to `migrations/`.
Use `CREATE TABLE IF NOT EXISTS`, indexes, and an `updated_at` trigger on the
shared `touch_updated_at()` function from
`migrations/000_updated_at_trigger.sql` (see
`migrations/modules/content/006_add_posts.sql`). Migrations are applied at boot
in numeric order by `MigrationRunner` under an advisory lock.

## 2. Domain DTO: `domain/<Entity>.hpp`

Model after `src/core/users/domain/User.hpp` / `Role.hpp`. Three things, and **every
field appears in all three** — keep them in sync:

- the `struct` fields (use `std::optional<T>` for nullable columns);
- `static <Entity> from_row(const Row&)` — `row["col"].template as<T>()`,
  guard nullable columns with `if (!row["col"].is_null())`;
- `inline void to_json(nlohmann::json&, const <Entity>&)` (ADL — `json j = e;`
  just works).

**Never serialize secrets** in `to_json` (see `User::password_hash`). The
invariant is enforced by `tests/unit/test_domain_serialization.cpp` — add a
case there if your entity has a sensitive field.

## 3. Repository: `data/<Entity>Repository.{hpp,cpp}`

Extend `CrudBase` (model after `RoleRepository`, or `PostRepository`, which
keeps the `CrudBase` table in its `.cpp`; `UserRepository` is hand-written
because it joins roles):

- `class FooRepository : public CrudBase<FooRepository, Domain::Foo, std::string>`
  + four `static constexpr` constants (`kTable` / `kColumns` / `kIdColumn` /
  `kOrderBy`). CrudBase then supplies `find(id)` / `list(limit, offset)` /
  `count()` — don't re-hand-roll them. Hand-write only the bespoke writes.
- Typed exceptions deriving from the generic bases in
  `platform/db/RepoErrors.hpp` — `struct FooNotFound : NotFoundError` (→404),
  `struct DuplicateFoo : ConflictError` (→409). They carry their own code, so
  `with_repo_errors` maps them without knowing the concrete type.
- Every write wraps `Database::get().execute_write([&](auto& txn){…})`. The
  lambda MUST take `auto& txn` (it receives `detail::TracingTxn&`, not a raw
  `pqxx::work&`). Use `execute_read_primary` for read-after-write.
- Two more `execute_*` variants exist for forks (nothing in the template
  itself calls them — don't let that fool you into deleting them):
  - `execute_write_idempotent(fn)` — same as `execute_write` but with the
    liberal read-style retry classifier, which may REPLAY the whole
    transaction after a connection-class error whose commit already landed.
    Safe only for writes keyed by a natural key (UPSERT by name, DELETE by
    PK) where a replay converges instead of double-applying.
  - `execute_transaction(IsolationLevel, fn)` — multi-statement transaction
    at `ReadCommitted` / `RepeatableRead` / `Serializable` (one-arg overload
    defaults to ReadCommitted). Retry classification matches
    `execute_write` (only PG-confirmed 40001/40P01 rollbacks — exactly what
    Serializable produces under contention).

  Both are pinned by real-Postgres tests in
  `tests/integration/test_database.cpp` and compile-checked against the DI
  seam in `tests/unit/test_database_seam.cpp`.
- Wrap UNIQUE/FK-tripping writes in `detail::translate_sql(...)`
  (`platform/db/SqlErrors.hpp`) to turn a SQLSTATE into your typed exception —
  otherwise a constraint violation surfaces as a raw 500. For the ubiquitous
  single-SQLSTATE case use the `detail::throw_on` factory as the translator:
  `detail::throw_on<DuplicateFoo>("23505")` (see `UserRepository::create`).
- **Per-user resources:** add `static constexpr const char* kOwnerColumn =
  "owner_id";` to unlock CrudBase's `find_owned/list_owned/count_owned`, and
  gate the controller with `API_REQUIRE_OWNER`. Plain `find`/`list` on an owned table is
  an IDOR.
- The repository must NOT know about HTTP. It throws; the controller maps.

## 4. Controller: `api/<Entity>Controller.{hpp,cpp}`

Model after `PostsController`: route macros and declarations in the `.hpp`,
handler bodies in the `.cpp`. Includes: `platform/http/Guards.hpp`,
`platform/http/HandlerSupport.hpp`, `platform/http/RequestUtils.hpp`, `platform/http/Validation.hpp`,
`platform/utils/ErrorResponse.hpp` — **never** `app/Api.hpp` (include cycle).

Per handler:
1. First line: a guard from `Guards.hpp` —
   `API_REQUIRE_ADMIN(req, callback)` or `API_REQUIRE_PRINCIPAL(req, callback, p)`.
   Every mutating endpoint needs one (under `AUTH_MODE=none` it's a no-op, so
   it never gets in the way during dev — but it's there for prod). A module's
   master switch is not checked here: `Platform::Feature` handles it
   ([MODULES.md](MODULES.md)).
2. UUID path params: `if (!require_valid_uuid(id, callback)) return;`
   (`Guards.hpp`) — don't hand-roll the `is_valid_uuid` + 400 pair.
3. Parse + validate: `Validation::parse_body(req, body, callback)` then
   `Validation::require/email/string_length`, accumulate into
   `Validation::Errors`, bail with `Validation::response_400(errs)`.
4. Repository call inside `with_repo_errors(callback, "op", [&]{ … })`
   (`HandlerSupport.hpp`) — it maps `Duplicate*`→409, `*NotFound`→404,
   anything else→500-with-log. Don't hand-roll the catch ladder.
5. List endpoints: `parse_page_params(req, default, max)` →
   `Response::paginated(to_json_array(items), total, page.limit, page.offset)`
   (see `AdminController::listUsers`).
6. Success: `Response::ok(...)` / `Response::created(...)` — never build the
   `HttpResponse` by hand.
7. **`callback(...)` exactly once on every path**, including early returns and
   the guard expansions.

When a handler has rules (who may do what, tokens, side effects, order of
steps), put them in the feature's `app/` folder: the controller parses with a
`*Requests` function, calls the use case inside `with_repo_errors` and answers.
The use case takes its storage as an interface and its outside effects as
functions, so a unit test needs no database or Redis. Examples:
`core/admin/app/UserAdmin`, `core/account/app/SelfService`,
`core/auth/app/SignIn`. Plain owner-scoped CRUD stays in the controller.

Storage has one shape, in the owner's `data/` folder:

- `<X>Repository` holds the SQL;
- `<X>Store` is the interface with what the use cases need;
- `Pg<X>Store` implements it over the repositories, and a test implements it
  with a fake. Where steps must share a transaction it is a unit of work
  (`core/users/data/UserStore.hpp`).

`modules/content/data/` is the smallest example. Code without rules calls the
repository and needs no store.

## 5. Routes and OpenAPI

`docs/openapi.yaml` is edited by hand. `python3 scripts/gates openapi-drift`
compares the controllers with the spec by `(method, path)`. It does **not**
compare schema bodies. The e2e tests validate real responses against the spec
for the calls they make, using `tests/e2e/openapi.gen.json`, so run
`python3 scripts/gates openapi-json` after editing the spec.

## 6. Frontend: `frontend/`

- Types come from `docs/openapi.yaml` via `npm run gen:api`
  (openapi-typescript writes `src/platform/lib/api/schema.gen.ts`); import the
  flat aliases from `@/platform/lib/api/types`.
- Query keys: never inline string tuples. Core keys are in
  `src/platform/lib/api/queryKeys.ts`, a module's in its `lib/queryKeys.ts`.
  Shared query hooks sit next to their owner (`core/admin/hooks/useAdminRoles.ts`).
- List pages: `usePagedQuery` + `PaginationFooter` + `DataTable`;
  create/update/delete through `useApiMutation`.
- Routes: a module lists its own in `index.tsx` with a `guard`; core routes are
  in `src/app/routes/manifest.tsx`.

## 7. Tests

- Integration suites extend `TestHelpers::CoreBackedTest` (`config_overrides`,
  `requires_postgres`, `post_init`) and use `make_request`, `authed` and
  `truncate_users` from `tests/test_helpers.hpp`.
- Buckets are classified by DIRECTORY: `unit/` needs no services,
  `integration/` and `api/` need Postgres and Redis, `e2e/` runs a real server.
  The same folders exist under `tests/modules/<name>/`.
  `python3 scripts/gates test-buckets` fails on a suite name used in both the
  unit and the integration bucket.

## What NOT to reach for

These were considered and rejected as overengineering for a starter template:
generic `Repository<T>` (the `execute_*` lambdas already are the base layer),
a use case for plain CRUD (rules go in `app/`, reads and CRUD without rules stay
in the controller), an `IDatabase` interface for mocking (use cases take a
storage interface, repositories are tested
integration-style against real Postgres), and a schema-driven form generator.
Keep handlers readable and the flow visible in one file.

## Layers

`src/` has four roots; `frontend/src/` repeats them. The `module-deps` gate
enforces the includes.

| From | May include |
|---|---|
| `app` | anything (only `app/Api.hpp` and `app/Features.cpp` may include a module) |
| `modules/<name>` | `platform`, `core/users`, itself |
| `core/<name>` | `platform`, `core/users`, itself |
| `core/users` | `platform`, itself |
| `platform` | `platform` |

No include cycle between directories outside `app/`; `platform/utils` includes
only itself.

## API versioning

Business routes are literal `/api/v1/...` strings (no shared prefix macro: the
route gates read the literals). Probe routes (`/healthz`, `/ready`, `/health`,
`/metrics`) stay unversioned. Within a major version the API only grows: add
fields, endpoints and optional parameters; never remove, rename, retype or
tighten. Breaking routes go to `/api/v2` beside v1.

## Gotchas — hard-won rules

These don't fall out of reading the code; they were learned the hard way.

1. **Where code goes.** Templates and small leaf code stay in `.hpp`; other bodies go into a paired `.cpp`, compiled once into the `app_core` library. CMake globs `src/*.cpp` recursively, so a new file needs no CMake edit. Route macros (`ADD_METHOD_TO`) stay in the controller `.hpp`: the route gates read only headers.
2. **The controllers are the route list.** `openapi-drift` fails CI when a route and the spec disagree. Controllers include `platform/http/Guards.hpp` + `platform/http/RequestUtils.hpp` but NOT `app/Api.hpp` (cycle).
3. **JSON: nlohmann::json only, never jsoncpp.** Drogon uses jsoncpp internally, but project code is all nlohmann. Parse with `json::parse(req->body())`, respond with `data.dump()` + `CT_APPLICATION_JSON`. **Never call `req->getJsonObject()`.**
4. **`AUTH_MODE=none` by default** — every endpoint public. On any mutating endpoint add a guard from `platform/http/Guards.hpp` (`API_REQUIRE_ADMIN` / `API_REQUIRE_PRINCIPAL`) or `Security::Auth::require_role(...)`, or document why it's public.
5. **`Core::initialize()` has a strict init order:** Config → Observability → Database → Migrations → Cache → Storage → Messaging → Tasks → Security → Jobs → Mailer, then each feature's `initialize`; shutdown is the reverse. Don't reorder (Cache uses Observability metrics; Database depends on Config).
6. **`req->attributes()->get<T>(key)` on a miss returns a default-constructed `T`** (older Drogon threw `std::out_of_range` — both exist). Never rely on the throw: `find(key)` first, then `get<T>` — see `Security::Auth::principal_of`. An empty principal reaching SQL as a uuid has crashed a handler before.
7. **Every Redis call is fail-open** — except counters. `CacheManager` methods swallow `sw::redis::Error` (via the private `guarded_` wrapper) and log a warn; but `incr`/`decr` log and RETHROW (a counter silently stuck at a default would corrupt rate accounting). Wrap direct `get_client()` calls in try/catch.
8. **Drogon's log level is hardcoded in `app/main.cpp` (`Logger::kInfo`).** `LOG_LEVEL` only affects spdlog. For Drogon debug, edit `setLogLevel` in `app/main.cpp`.
9. **`callback(...)` exactly once on every path** — including exceptions and early returns — or the client hangs until timeout.
10. **Tests don't call controller methods directly with a fake `req`** — use `tests/test_helpers.hpp` (`make_request(...)`).
11. **`docs/openapi.yaml` is edited by hand.** The drift checker compares `(method, path)`; update the spec on any route change.
12. **`make migrate-reset` / `make down-v` / `make dist-clean` are destructive** (drop data) — don't run them casually.
13. **Validate Helm before pushing chart changes: `make helm-validate`.** It renders the umbrella with `values-ci.yaml` and asserts deploy invariants (ingress port == service port, `baseDomain` expanded, `MAIL_VIA_JOBS` injected). Gotcha: `MAIL_VIA_JOBS` only renders on the api when `cpp-api.mail.enabled: true` (`deployment.yaml` gates `{{- if .Values.mail.enabled }}`). Vendored `helm/*/charts/*.tgz` are gitignored — run `helm dependency build` (which `helm-validate` does) before rendering/deploying.
14. **PCH `REUSE_FROM` is a single fragile build point.** integration/e2e/worker tests `REUSE_FROM` the unit PCH; flag drift (esp. sanitizer defines) silently breaks reuse or forces a full rebuild — which is why the ASan build lives in a separate `build-san` tree. Changing the `HEAVY_PCH` set or flags → rebuild all test buckets AND the sanitizer build.
15. **Test fixtures never bind a Prometheus exposer.** `TestHelpers::minimal_config()` sets `observability.metrics_address` to `""` — registry only, no CivetWeb HTTP server. Binding one costs a FLAT ~2 s per test in TearDown (the exposer's listener thread parks in a 2000 ms poll quantum and `~Exposer` waits it out). The bind path is covered once, on a real port, in `tests/unit/test_observability.cpp`. Don't put a real `metrics_address` into a fixture config.
16. **Never edit an applied migration.** `schema_migrations` records a sha256 checksum per applied file; the runner refuses to boot when an applied file's on-disk hash differs. A database that already recorded version N will never re-run `NNN_*.sql`, so an in-place edit silently never reaches it — ship a new migration with idempotent re-declarations (`IF NOT EXISTS`, `DO $$` guards) instead.
17. **Multi-table test cleanup goes through `TestHelpers::wipe_app_data()`.** It is the one place that knows the FK order (users CASCADE before extra roles; audit_log and used_tokens ride one TRUNCATE) and re-seeds migration 001's two roles. Don't hand-roll TRUNCATE/DELETE sequences in fixtures.
18. **Never accumulate with a self-referencing upsert** (`INSERT ... ON CONFLICT (k) DO UPDATE SET x = t.x + EXCLUDED.x`) through `Database::execute_write`. In a downstream fork every second-or-later write computed as though the existing row's value were 0 — invisible for positive deltas, fatal for negative ones (`CHECK` violations on refunds). CI evidence proved the conflicting row WAS detected and visible earlier in the same transaction, yet the self-referencing SET still read it as absent; the root cause was never found (forensics: site fork, commit b676430). Safe idiom: `INSERT ... ON CONFLICT DO NOTHING` (materialize the row so it can be locked) → `SELECT ... FOR UPDATE` → compute the new total in C++ → plain `UPDATE`.
19. **After-response side effects go through the 4-arg `with_repo_errors` overload** (email dispatch, enqueue, webhook fire): `after_fn` runs once the guarded block completed, OUTSIDE the catch ladder, so a throwing side effect can never fire `callback` a second time. Stash results into a `std::optional` captured by reference if `after_fn` needs them (learned downstream: a receipt-email dispatch inside the guarded lambda double-fired the callback).
20. **Events that must not be lost go through the transactional outbox** (`src/platform/jobs/Outbox.hpp`, migration 010, opt-in via `OUTBOX_DRAIN_INTERVAL_SEC`). The after-response hook above is best-effort BY DESIGN: a process dying between the DB commit and `Jobs::submit` loses the event, and a failed submit is only logged. Fine for a re-requestable confirm-email; not fine for money paths, where "wallet debited but the receipt/webhook never fired" is a truth defect someone repairs by hand. There, write the event in the SAME transaction as the ledger write — commit makes both durable, rollback erases both — and the periodic drain relays it to the job queue (at-least-once; handlers must tolerate a duplicate, which Jobs' retry/lease paths already require). A billing-fork receipt dispatch is three lines inside the existing wallet transaction:
    ```cpp
    // inside Database::execute_transaction([&](auto& txn) { ... ledger write ... 
    if (result.credited)  // same dedupe gate BillingEmails::receipt documents
        Jobs::Outbox::enqueue(txn, Email::SendEmail::kJobType,
                              {{"to", user.email}, {"subject", subject}, {"text", text}});
    ```
    The template's own email flows deliberately stay on the after-response path (bit-for-bit unchanged behaviour) — the outbox is the upgrade a fork opts specific call sites into, not a global rewire.

### Frontend gotchas

- **`schema.gen.ts`** is a committed stub so `git clone` builds; `npm run gen:api` (or `make frontend-gen-api`) regenerates it from `docs/openapi.yaml`. CI always regenerates before `tsc`.
- **HttpOnly cookies — not readable from JS.** Sessions live in `__Host-access` + `__Host-refresh`; the SPA relies on `useMe()` (TanStack Query) to check auth.
- **Same-origin only.** Dev: Vite proxy `/api → :8080`. Prod: nginx `proxy_pass /api → app:8080`. No CORS config needed.
- **Permission bitmask mirror.** `frontend/src/core/users/lib/permissions.ts` duplicates `Domain::Permission::k*` — change both together (a drift test enforces it).
- **No auto-login after register** — the flow goes to `/account/check-email`; the user clicks the email link, then logs in.
- **Self-protection in the admin UI.** The backend returns 400 on self-delete / self-role-change; the UI disables those controls when `me.id === target.id`.

### Where to look (question → file)

| Want to… | Look at / run |
|---|---|
| Add or remove a feature | [MODULES.md](MODULES.md) |
| Bring up the whole stack | `make up && make frontend-up` |
| Create an admin | `<bin> --create-admin EMAIL [PASS]` |
| Debug routes / health / traces | `make routes` / `make health` / `make tail-trace TID=<id>` |
| Regenerate frontend types | `make frontend-gen-api` |
| Run "like CI" locally | `make ci-local` |
| Check spec ↔ code drift | `python3 scripts/gates openapi-drift` |
| Validate Helm render | `make helm-validate` |
| Worked CRUD example | `docs/EXAMPLES.md` |
| Must-not-lose event dispatch (outbox vs after-response) | `src/platform/jobs/Outbox.hpp` (doc comment is the decision guide; gotcha 20 above has the worked example) |
| Money / ledger / payment-provider reference | `src/modules/billing/data/Wallet.hpp` (billing module: append-only ledger, idempotent capture/refund/spend — spend is reference-keyed via migration 009's partial unique index, no HTTP endpoint (charging is fork domain), integer-only money; best-effort emails in `src/modules/billing/emails/BillingEmails.hpp`) |
| Layer rules and API versioning | [Layers](#layers), [API versioning](#api-versioning) |
