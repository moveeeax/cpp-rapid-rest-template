# Worked examples

Real files to copy. The steps for adding a feature are in
[MODULES.md](MODULES.md), the rules for each layer in
[CONVENTIONS.md](CONVENTIONS.md).

## A CRUD module: `content`

Posts and uploads, off by default (`CONTENT_ENABLED=false`).

| Layer | File under `src/modules/content/` |
| --- | --- |
| Feature description | `Module.cpp` |
| Module switch | `Enabled.hpp`, `.routes` in `Module.cpp` |
| Routes and handlers | `api/PostsController.{hpp,cpp}` |
| Request parsing | `api/PostRequests.{hpp,cpp}` |
| Rules | `app/PostService.{hpp,cpp}` |
| Storage interface | `data/PostStore.hpp`, `data/PgPostStore.{hpp,cpp}` |
| SQL | `data/PostRepository.{hpp,cpp}` (`CrudBase`, `translate_sql`, `throw_on`) |
| Type | `domain/Post.hpp` |

The rest of the module:

- schema: `migrations/modules/content/006_add_posts.sql`
- use-case test with no database: `tests/modules/content/unit/test_post_service.cpp`
- repository test against Postgres: `tests/modules/content/integration/test_post_repository.cpp`
- HTTP test: `tests/modules/content/e2e/test_content_e2e.cpp`
- frontend: `frontend/src/modules/content/`

## Other patterns

| Pattern | File |
| --- | --- |
| Plain table on `CrudBase` | `src/core/users/data/RoleRepository.{hpp,cpp}` |
| Hand-written repository with a join | `src/core/users/data/UserRepository.{hpp,cpp}` |
| Owner-scoped rows (`kOwnerColumn`) | `src/modules/billing/data/BillingRepository.hpp` |
| Money: append-only ledger, idempotent writes | `src/modules/billing/data/Wallet.{hpp,cpp}` |
| Job types registered by a feature | `src/core/users/Module.cpp` |
