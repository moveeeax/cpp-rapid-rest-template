window.BENCHMARK_DATA = {
  "lastUpdate": 1798629666736,
  "repoUrl": "https://github.com/moveeeax/cpp-rapid-rest-template",
  "entries": {
    "Throughput": [
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "bf127824654082a3215ace82c0b3495cf6daceb4",
          "message": "fix(bench): make bind-mounted logs dir writable for the app container uid (#9)",
          "timestamp": "2026-08-07T05:17:33Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/bf127824654082a3215ace82c0b3495cf6daceb4"
        },
        "date": 1786080376479,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 21454.53,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8485.98,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "bf127824654082a3215ace82c0b3495cf6daceb4",
          "message": "fix(bench): make bind-mounted logs dir writable for the app container uid (#9)",
          "timestamp": "2026-08-07T05:17:33Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/bf127824654082a3215ace82c0b3495cf6daceb4"
        },
        "date": 1786081023033,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 27237.53,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9738.3,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "53560dffd71d8ad57fe1703468ce78c03d7e0da5",
          "message": "ci(bench-nightly): temporarily move cron to 01:00 UTC to verify the schedule path",
          "timestamp": "2026-08-08T00:47:05Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/53560dffd71d8ad57fe1703468ce78c03d7e0da5"
        },
        "date": 1786158330945,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 21037.07,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8497.91,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "f156daacc45bd3d1539aeff7820c846731c4c508",
          "message": "ci(bench-nightly): restore nightly cron to 03:20 UTC after schedule-path verification",
          "timestamp": "2026-08-08T03:06:49Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/f156daacc45bd3d1539aeff7820c846731c4c508"
        },
        "date": 1786164038755,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 21002.18,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8237.81,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "7385511a6882f41ca8001f594c3990afcc4166f9",
          "message": "fix(docker): ship ca-certificates in the runtime image\n\nWithout the CA bundle every outbound TLS from the app fails — found live as\nthe Mailer's SMTP STARTTLS to Brevo dying with 'Problem with the SSL CA\ncert'. The reference fork hit and fixed the identical failure in prod; the\nbackport missed it because no task diffed the runtime image stage.",
          "timestamp": "2026-08-09T04:21:08Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/7385511a6882f41ca8001f594c3990afcc4166f9"
        },
        "date": 1786250545645,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 21062.67,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8532.64,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786338402755,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 26939.18,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9489.5,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786423957086,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 43213.9,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 15975.77,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786511743203,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 21002.81,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8396.17,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786598347606,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 21390.1,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8469.02,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786684465900,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 33848.87,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12218.26,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786766740741,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 27492.74,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9681.18,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786853470027,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 34549.29,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12375.68,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786940132087,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 20839.14,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8135.08,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1787026181683,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 47271.46,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17010.75,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1787113745338,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 33552.33,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12258.37,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1787200369840,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 26918.65,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9436.72,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "2f03cfbc5d1d97582caf74623d2495290685520c",
          "message": "docs: changelog for wave 2 (downstream hardening), mark the plan executed (#28)",
          "timestamp": "2026-08-20T21:17:54Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/2f03cfbc5d1d97582caf74623d2495290685520c"
        },
        "date": 1787285662383,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40654.22,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 15923.5,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "c0145ae560df381b53ff7262ba04ee67ed174b0e",
          "message": "feat(orgs): add-orgs.sh multi-tenancy starter + org-scoped scaffolding (#25) (#40)\n\nMulti-tenancy as a generator option, not a runtime flag: add-orgs.sh\ninstalls src/tenancy/ (OrgCrudBase with no unscoped reads, fail-closed\nOrgContext, deny-by-default role matrix), the organizations API, org\nguards, the org claim mint, migration and four test suites — one-shot,\nanchor-checked patches, refuses a second run. new-resource.sh gains\n--org-scoped (repo on OrgCrudBase, handlers open with the org guard\npair, org_id FK in the migration) and fails clearly when the kit is\nabsent. Template itself only grows the passive half: AuthPrincipal::org\nplus optional \"org\" claim parsing in verify_jwt. docs/ORGS.md covers\nthe two role layers, claim/switch semantics and instant revocation.",
          "timestamp": "2026-08-21T21:34:53Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/c0145ae560df381b53ff7262ba04ee67ed174b0e"
        },
        "date": 1787371817921,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40020.09,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8467.06,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "76e614adf3d89fc4561e3a6570f28ca71937ba66",
          "message": "arch(phase2): core and middleware bodies de-inlined into app_core (#46)\n\n* arch(phase2): core and middleware bodies de-inlined into app_core\n\nThird and final phase-2 pair, same shape as billing (934f753) and jobs\n(f355b3a): non-template bodies of core/Core (Application init/shutdown\norchestration, config validation, metric registrars, health registry,\nsingleton) and api/Middleware (the full advice chain, short_circuit,\naccess log + HTTP metrics, docs endpoints) moved to paired .cpp files the\napp_core GLOB picks up with no CMake edit. Behavior unchanged.\n\nHeaders: 1646 -> 353 lines (Core.hpp 867 -> 243, Middleware.hpp\n779 -> 110); 1470 lines of bodies now compile once in app_core (Core.cpp\n750, Middleware.cpp 720) instead of per-TU.\n\nIncludes that left the headers: Core.hpp dropped its 13 subsystem\nincludes (database/pqxx, cache/redis++, jobs, messaging/Kafka,\nbilling/PayPal, email, storage, security x3, tasks,\nobservability/OTel+prometheus, Pg, Strings, version.hpp, direct spdlog)\n— it now carries only std containers, core/Modules.hpp and\nutils/Config.hpp; Middleware.hpp dropped the OTel SDK, spdlog,\nRequestUtils and the security/observability/utils module headers — only\ndrogon/HttpRequest.h + HttpResponse.h survive for the short_circuit\nsignature.\n\nFile-local state moved behind anonymous namespaces in the .cpp files:\nthe global_app singleton (global_jobs pattern), the HTTP metric families\nand duration buckets, the HSTS registration-time settings, and the\ndetail/access_log_detail helpers (no external consumers — verified by\ngrep). check-module-deps.sh now allowlists core/Core.cpp as Core.hpp's\nown body file (rule 2, selftest still 14/14); docs/module-deps.txt edges\nare unchanged — Core.cpp keeps the same core -> * edges the header had,\nMiddleware.cpp the api -> * ones. Consumers got their own includes for\nwhat they use: main.cpp spdlog+nlohmann, tests/test_helpers.hpp\nutils/Retry.hpp.\n\n* fix(phase2): test_billing_metrics lost transitive PayPalClient include via slim Core.hpp",
          "timestamp": "2026-08-22T19:50:42Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/76e614adf3d89fc4561e3a6570f28ca71937ba66"
        },
        "date": 1787458399548,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 61238.54,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12735.74,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787545034682,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 72564.16,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 15436.36,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787631079173,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 85538.71,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 18632.13,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787717685237,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39241.99,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8208.7,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787840681659,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 77008.02,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17170.93,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787931355721,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 46544.07,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9609.2,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787998734231,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40330.21,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8333.46,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788081994704,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 47360.81,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9339.03,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788170383158,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 46574.15,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9303.57,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788252856844,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 38874.71,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8174.48,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788336388846,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 45582.2,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9392.92,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788423374068,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39765.37,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8322.79,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788509446500,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40172.61,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8416.25,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788594735037,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 73797.79,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 15803.51,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788681908839,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 61454.96,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12382.14,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788770103594,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 38822.02,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8100.93,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788855432984,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 59947.91,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12052.29,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788942116920,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39559.62,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8309.29,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789029497401,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 85945.54,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 18623.69,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789201896450,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39306.23,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8233.49,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789289763305,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39516.48,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8138.67,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789378389985,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 46874.95,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9595.97,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789463515165,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 61333.3,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12588.95,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789549942144,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40977.06,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8448.24,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789634765702,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 44255.56,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9362.27,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789719746174,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39820.45,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8332.32,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789805473237,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 85827.58,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 18870.75,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789893773459,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40309.2,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8346.62,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789981542798,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 81869.54,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17619.84,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790066395652,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 61318.53,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12620.1,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790152955173,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 61480.29,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12703.6,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790238928904,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 96897.95,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 20234.95,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790326583583,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39460.71,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8097.84,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790412177481,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 81241.66,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 18220.79,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790502230395,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 93844.04,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 19007.76,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790589402393,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 74153.53,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 15737.66,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790675859175,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 46180.49,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9577.97,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790761791710,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40654.23,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8455.69,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790851614188,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39181.47,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8205.92,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790936672572,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39796.76,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8291.71,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791020235446,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 74056.54,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 16871.17,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791109486770,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40484.85,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8452.66,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791197772353,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 81994.33,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 18289.1,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791283797230,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 75290.37,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17830.96,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791370480212,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 38585.13,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8083.87,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791457642663,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 61402.55,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12377,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791544347267,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39734.43,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8319.73,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791627718322,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 61547.01,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12673.93,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791714541400,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 73632.11,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17036.79,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791804682665,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39428.31,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8310.72,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791889834063,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 60237.33,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12180.89,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791969671899,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39530.94,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8345.79,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792054683201,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39693.2,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8235.97,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792139968875,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 70521.2,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 16371.55,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792225172115,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 60941.43,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12913.49,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792312800068,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39592.17,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8256.83,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792402005835,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 61818.2,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12496.43,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792487379809,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 63489.89,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 13609.2,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792574032408,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 43048.91,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8749.39,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792660640154,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40846.12,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8431.39,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792746606031,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39785.35,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8355.06,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792831555700,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39897.51,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8344.24,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792918983739,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39003.46,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8323.35,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793006769367,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 73372.65,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17365.5,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793093943736,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40316.17,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8281.73,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793182729495,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39828.69,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8254.65,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793270412666,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40901.18,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8394.72,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793356913081,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 61864.94,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12766.3,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793441999738,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 41581.23,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8254.79,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793531407075,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40949.98,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8276.26,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793620419835,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 48457.34,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 9661.95,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793705606439,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 41475.88,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8273.83,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1793790585153,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 106680.41,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 23722.86,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1793877178170,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 39765.9,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8272.21,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1793963361676,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 41453.3,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8317.72,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794047388113,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 78114.62,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 16279.34,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794225036782,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 62069.58,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12201.47,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794310161579,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40947.82,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8321.71,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794395662200,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 65769.98,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12552.79,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794484089804,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 82886.08,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17981.4,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794569433561,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 83675.15,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17920.89,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794654494039,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 62647.24,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12795.9,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794742307658,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 67171.37,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12346.07,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794830191808,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 79191.48,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17617.69,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794918835648,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 43468.3,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8598.94,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795004138539,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 105111.62,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 20234.45,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795091007424,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 65884.23,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12980.22,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795177027140,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 66392.22,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12922.63,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795261122623,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 106902.85,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 20471.03,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795348866839,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 66407.29,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 13191.29,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795440876772,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 43320.56,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8537.25,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795530227837,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 78677.45,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 15697.19,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795613352182,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 102440.58,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 20498.02,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795698894022,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 65126.45,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 13080.36,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795784912426,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 65041.28,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 11947.49,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795869076433,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 43290.27,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8755.27,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795955310512,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 107412.93,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 23781.75,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796048819677,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 43657.46,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8652.37,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796161654971,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 64874.18,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12578.1,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796266359638,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 90062.6,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 19562.7,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796360500147,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 43455.21,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8681.4,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796474152849,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 64705.5,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12236.62,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796560762002,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 43491.45,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8545.55,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796652530748,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 66176.8,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12256.15,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796742169435,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 65410.45,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12622.48,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796836814684,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 109865.82,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 23654.03,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796928820850,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 89073.73,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17097.72,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797101207940,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 83786.73,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 18640.65,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797185979729,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 108573.31,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 23724.38,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797278256784,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 66333.74,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12896.69,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797378978639,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 40441.07,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8307.13,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797433749553,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 43673.49,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 8461.31,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797502952187,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 110919.04,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 23944.02,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797588775501,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 65312.2,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12885.89,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797673437030,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 84823.37,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 18234.43,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797760886492,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 76271.99,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 15526.19,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797851418680,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 106402.09,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 23307.22,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797936667375,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 92521.69,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 18504.04,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798022352249,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 86621.82,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 18250.42,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798109830847,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 111408.23,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 24308.73,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798197023014,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 65516.06,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12615.61,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798281495118,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 66192.67,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 13137.85,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798369041388,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 81691.27,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 16402.41,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798460415630,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 38484.1,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 7522.85,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798544174545,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 84390.95,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 17325.97,
            "unit": "req/s"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798629663982,
        "tool": "customBiggerIsBetter",
        "benches": [
          {
            "name": "healthz req/s",
            "value": 65101.69,
            "unit": "req/s"
          },
          {
            "name": "jobs req/s",
            "value": 12569.6,
            "unit": "req/s"
          }
        ]
      }
    ],
    "Latency & footprint": [
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "bf127824654082a3215ace82c0b3495cf6daceb4",
          "message": "fix(bench): make bind-mounted logs dir writable for the app container uid (#9)",
          "timestamp": "2026-08-07T05:17:33Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/bf127824654082a3215ace82c0b3495cf6daceb4"
        },
        "date": 1786080379011,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 8.96,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 22.66,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.84,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.35,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 110.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 895,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "bf127824654082a3215ace82c0b3495cf6daceb4",
          "message": "fix(bench): make bind-mounted logs dir writable for the app container uid (#9)",
          "timestamp": "2026-08-07T05:17:33Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/bf127824654082a3215ace82c0b3495cf6daceb4"
        },
        "date": 1786081024649,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 6.95,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 19.53,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 19.54,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 40.72,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 110.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 888,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "53560dffd71d8ad57fe1703468ce78c03d7e0da5",
          "message": "ci(bench-nightly): temporarily move cron to 01:00 UTC to verify the schedule path",
          "timestamp": "2026-08-08T00:47:05Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/53560dffd71d8ad57fe1703468ce78c03d7e0da5"
        },
        "date": 1786158334071,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 8.93,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 23.59,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.69,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 52,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 110.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 880,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.8,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "f156daacc45bd3d1539aeff7820c846731c4c508",
          "message": "ci(bench-nightly): restore nightly cron to 03:20 UTC after schedule-path verification",
          "timestamp": "2026-08-08T03:06:49Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/f156daacc45bd3d1539aeff7820c846731c4c508"
        },
        "date": 1786164041709,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 9.14,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 21.76,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.35,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 50.96,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 110.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 902,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "7385511a6882f41ca8001f594c3990afcc4166f9",
          "message": "fix(docker): ship ca-certificates in the runtime image\n\nWithout the CA bundle every outbound TLS from the app fails — found live as\nthe Mailer's SMTP STARTTLS to Brevo dying with 'Problem with the SSL CA\ncert'. The reference fork hit and fixed the identical failure in prod; the\nbackport missed it because no task diffed the runtime image stage.",
          "timestamp": "2026-08-09T04:21:08Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/7385511a6882f41ca8001f594c3990afcc4166f9"
        },
        "date": 1786250547835,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 9.13,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 22.06,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.06,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 47.76,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 830,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786338404761,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 7.04,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 19.35,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 20.53,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 42.34,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 915,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.8,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786423961582,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.4,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.66,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 12.58,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 26.07,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 852,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786511745507,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 9.12,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 22.7,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.22,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 47.73,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 837,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786598350411,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 9.04,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 22.64,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.58,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 50.51,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 886,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786684469663,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 5.58,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 15.82,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 16.9,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 33.92,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 772,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786766743566,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 6.92,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 18.46,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 20.19,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 42.8,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 885,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786853473141,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 5.45,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.1,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.87,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.97,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 798,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1786940134933,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 9.21,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 23.31,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.14,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 47.19,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 929,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1787026185998,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.96,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 13.99,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.77,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 24.25,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 113.7,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 914,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1787113747537,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 5.63,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.21,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.76,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.69,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 107.5,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 822,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "id": "9535dcb00ff23230cf2d0c7e51be23b93a270c0b",
          "message": "docs: changelog for 1.5.3",
          "timestamp": "2026-08-09T11:45:46Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/9535dcb00ff23230cf2d0c7e51be23b93a270c0b"
        },
        "date": 1787200372899,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 7.03,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 20.49,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 20.34,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 45.32,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 107.5,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 901,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "2f03cfbc5d1d97582caf74623d2495290685520c",
          "message": "docs: changelog for wave 2 (downstream hardening), mark the plan executed (#28)",
          "timestamp": "2026-08-20T21:17:54Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/2f03cfbc5d1d97582caf74623d2495290685520c"
        },
        "date": 1787285665339,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.66,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 13.78,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 12.29,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 24.75,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 107.6,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 804,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 6.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "c0145ae560df381b53ff7262ba04ee67ed174b0e",
          "message": "feat(orgs): add-orgs.sh multi-tenancy starter + org-scoped scaffolding (#25) (#40)\n\nMulti-tenancy as a generator option, not a runtime flag: add-orgs.sh\ninstalls src/tenancy/ (OrgCrudBase with no unscoped reads, fail-closed\nOrgContext, deny-by-default role matrix), the organizations API, org\nguards, the org claim mint, migration and four test suites — one-shot,\nanchor-checked patches, refuses a second run. new-resource.sh gains\n--org-scoped (repo on OrgCrudBase, handlers open with the org guard\npair, org_id FK in the migration) and fails clearly when the kit is\nabsent. Template itself only grows the passive half: AuthPrincipal::org\nplus optional \"org\" claim parsing in verify_jwt. docs/ORGS.md covers\nthe two role layers, claim/switch semantics and instant revocation.",
          "timestamp": "2026-08-21T21:34:53Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/c0145ae560df381b53ff7262ba04ee67ed174b0e"
        },
        "date": 1787371821292,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.6,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.71,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.09,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.35,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 108,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 901,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "76e614adf3d89fc4561e3a6570f28ca71937ba66",
          "message": "arch(phase2): core and middleware bodies de-inlined into app_core (#46)\n\n* arch(phase2): core and middleware bodies de-inlined into app_core\n\nThird and final phase-2 pair, same shape as billing (934f753) and jobs\n(f355b3a): non-template bodies of core/Core (Application init/shutdown\norchestration, config validation, metric registrars, health registry,\nsingleton) and api/Middleware (the full advice chain, short_circuit,\naccess log + HTTP metrics, docs endpoints) moved to paired .cpp files the\napp_core GLOB picks up with no CMake edit. Behavior unchanged.\n\nHeaders: 1646 -> 353 lines (Core.hpp 867 -> 243, Middleware.hpp\n779 -> 110); 1470 lines of bodies now compile once in app_core (Core.cpp\n750, Middleware.cpp 720) instead of per-TU.\n\nIncludes that left the headers: Core.hpp dropped its 13 subsystem\nincludes (database/pqxx, cache/redis++, jobs, messaging/Kafka,\nbilling/PayPal, email, storage, security x3, tasks,\nobservability/OTel+prometheus, Pg, Strings, version.hpp, direct spdlog)\n— it now carries only std containers, core/Modules.hpp and\nutils/Config.hpp; Middleware.hpp dropped the OTel SDK, spdlog,\nRequestUtils and the security/observability/utils module headers — only\ndrogon/HttpRequest.h + HttpResponse.h survive for the short_circuit\nsignature.\n\nFile-local state moved behind anonymous namespaces in the .cpp files:\nthe global_app singleton (global_jobs pattern), the HTTP metric families\nand duration buckets, the HSTS registration-time settings, and the\ndetail/access_log_detail helpers (no external consumers — verified by\ngrep). check-module-deps.sh now allowlists core/Core.cpp as Core.hpp's\nown body file (rule 2, selftest still 14/14); docs/module-deps.txt edges\nare unchanged — Core.cpp keeps the same core -> * edges the header had,\nMiddleware.cpp the api -> * ones. Consumers got their own includes for\nwhat they use: main.cpp spdlog+nlohmann, tests/test_helpers.hpp\nutils/Retry.hpp.\n\n* fix(phase2): test_billing_metrics lost transitive PayPalClient include via slim Core.hpp",
          "timestamp": "2026-08-22T19:50:42Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/76e614adf3d89fc4561e3a6570f28ca71937ba66"
        },
        "date": 1787458403258,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.18,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.26,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 31.02,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 108.5,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 774,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787545037222,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.56,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 10.07,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 12.93,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 26.53,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 879,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787631081818,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.16,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 9.02,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.45,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 20.78,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 892,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787717689889,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.7,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.91,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.6,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 50.6,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 836,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787840685489,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.39,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 10.06,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.43,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 23.01,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 1545,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787931359037,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.94,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 15.59,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 20.51,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 42.69,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 888,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1787998736917,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.57,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.94,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.42,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.65,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 886,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788081997583,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.87,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 15.54,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 20.94,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 43.6,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 882,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788170387283,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.93,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.15,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 21.02,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 44.05,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 886,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788252861762,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.74,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.73,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.9,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.97,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 888,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788336391948,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.02,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.9,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 20.07,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 43.86,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 904,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788423377681,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.63,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.99,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 24.33,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 51.33,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 909,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788509449252,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.6,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.7,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.07,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.53,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 905,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788594737972,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.51,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 9.4,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 12.61,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 25.22,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 818,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788681911185,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 11.78,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.49,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 31.84,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 771,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.8,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788770106492,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.74,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 18.02,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 24.34,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 53.08,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 947,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788855436611,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.05,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.71,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 16.23,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 33.22,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 1056,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1788942121163,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.65,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.42,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 24.03,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.27,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 903,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789029500238,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.16,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.12,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.44,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 21.08,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 763,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789201900652,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.69,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.95,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.92,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 50.33,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 891,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789289773481,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.66,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.3,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.86,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.1,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 895,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.8,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789378393454,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.91,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 15.51,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 19.89,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 40.95,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 880,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789463518361,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 11.67,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 14.51,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 30.06,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 777,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e01f33e1d7934817a266d39f89ee2470bd64991f",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e01f33e1d7934817a266d39f89ee2470bd64991f"
        },
        "date": 1789549946882,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.51,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.69,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.9,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 47.97,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 837,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789634768847,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.17,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 15.14,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 21.09,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 46.68,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 850,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789719749065,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.63,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.25,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.96,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.12,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 897,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789805476215,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.16,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.34,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.31,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 20.95,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 768,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789893777498,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.58,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.57,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.54,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.74,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 881,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1789981546351,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.26,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.39,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.47,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 23.4,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 782,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790066398758,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.48,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.54,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.23,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 775,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 5.8,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790152959249,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.99,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 11.99,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 14.79,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 29.97,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 824,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790238931910,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.91,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 7.67,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 9.2,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 19.08,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 1265,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790326585846,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.67,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.64,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 24.8,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 53.94,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 891,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790412180060,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.27,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 9.53,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.65,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 21.48,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 731,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790502234108,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.97,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 7.77,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.02,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 20.12,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 1013,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790589405708,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.51,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 9.24,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 12.44,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 25.32,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 819,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790675862850,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.97,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.12,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 20.56,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 43.43,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 887,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790761794415,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.54,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.16,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.51,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.44,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 882,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790851616201,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.7,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.78,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.85,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.24,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 899,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1790936675221,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.64,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.73,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 24.7,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 51.04,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 892,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791020238366,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.49,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 10.44,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.59,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 23.67,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 774,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791109488827,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.55,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.17,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.12,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.91,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 896,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791197775548,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.24,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 9.32,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.68,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 21.58,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 728,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791283800153,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.44,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 11.1,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.38,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 23.53,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 759,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791370482799,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.76,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 18.5,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.38,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.22,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 901,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791457645912,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.99,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 11.72,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 16.35,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 34.24,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 770,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791544349146,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.63,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.22,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.68,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 50.36,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 903,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791627721271,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.98,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.38,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.61,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.1,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 765,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791714543920,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.49,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 11.53,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.59,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 23.66,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 766,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791804685628,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.68,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.87,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.86,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.62,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 891,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791889837215,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.04,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.71,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 16.07,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 33.01,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 801,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1791969674988,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.66,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.78,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.38,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.33,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 879,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792054686035,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.64,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.87,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.71,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.16,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 897,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792139971584,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.62,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 11.03,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.89,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 24.48,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 115.3,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 789,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792225175007,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.01,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.41,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.74,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 33.38,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 942,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792312802664,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.64,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.96,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.54,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.73,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 899,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792402008007,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.96,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.16,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.76,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.24,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 782,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792487383566,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.93,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 9.89,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 13.65,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 27.99,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 792,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792574035409,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.25,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.27,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 21.82,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 44.7,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 864,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792660643015,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.48,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 18.72,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.17,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.15,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 921,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792746608957,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.65,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.97,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.01,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 50.08,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 885,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792831558471,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.61,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.54,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.3,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.12,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 835,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1792918986063,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.72,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.43,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.52,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 51.84,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 886,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793006772041,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.49,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 11.13,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.9,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 22.19,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 760,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793093946647,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.56,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.09,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.4,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 47.03,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 875,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793182732306,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.63,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 17.5,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 21.91,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 46.21,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 881,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793270415948,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.44,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 19.02,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 24.94,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 55.01,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 919,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793356916162,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.97,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.82,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.36,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 31.21,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 882,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793442002602,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.38,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 18.89,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.27,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 50.36,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 917,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793531409424,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.45,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 18.83,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.76,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.77,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 930,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793620421970,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.79,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 16.09,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 20.86,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 43.02,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 935,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "39ed097af48ac6d64191fad3713994983b1e68d4",
          "message": "chore(release): 1.6.0 — modularity arc, billing module, fork tooling, CI hardening (#67)",
          "timestamp": "2026-08-23T16:14:45Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/39ed097af48ac6d64191fad3713994983b1e68d4"
        },
        "date": 1793705609766,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.39,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 20.3,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.66,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.26,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 916,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1793790602527,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.71,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.3,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 8.34,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 16.86,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 737,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1793877181840,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.58,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 20.04,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.95,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 52.35,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 908,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1793963363767,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.42,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 18.23,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 25.8,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 60.4,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 916,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794047390667,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.36,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 10.27,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.93,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 24.09,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 879,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794225039598,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.94,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 13.82,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.94,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.56,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 838,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794310164716,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.46,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 19.26,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.29,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.8,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 109.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 942,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794395665310,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.86,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.58,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.87,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.77,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 876,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794484092371,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.25,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 7.1,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.94,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 22.28,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 793,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794569436128,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.23,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 7.12,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.94,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 22.34,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 788,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.5,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794654496957,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 3.01,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 9,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.22,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 30.82,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 923,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794742310732,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.79,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.52,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 16.06,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.97,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 840,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794830194269,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.36,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 7.29,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.32,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 23.27,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 808,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1794918837820,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.31,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.84,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.82,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 47.83,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 1116,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795004141056,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.79,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.35,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 9.67,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 19.38,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 801,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795091010182,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.85,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.55,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 13.56,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 28.58,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 837,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795177030318,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.82,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.43,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.96,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 33.35,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 1255,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795261124961,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.76,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.28,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 9.59,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 19.28,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 798,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795348869501,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.83,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.54,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 14.73,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 30.94,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 843,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795440879809,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.32,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 13.15,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.51,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 49.27,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 989,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795530230983,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.39,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 7.15,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 12.76,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 25.99,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 892,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795613354935,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.84,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.42,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 9.85,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 19.92,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 808,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795698897831,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.88,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.7,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 14.93,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 30.36,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 858,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795784914954,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.88,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.76,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 16.36,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 33.22,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 933,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795869079565,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.34,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.65,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.12,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 45.24,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 964,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1795955312392,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.75,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.26,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 8.15,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 16.2,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 777,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796048822074,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.3,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.69,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.56,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 45.47,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 974,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796161657378,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.89,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.81,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.55,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 31.68,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 44.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 831,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.2,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796266362339,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.07,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 6.36,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.12,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 20.11,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 44.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 772,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796360502357,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.3,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 13.04,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.17,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 48.1,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 44.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 959,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796474156422,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.9,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.77,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 16,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.87,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 44.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 844,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796560765476,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.31,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.65,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.2,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 47.33,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 44.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 980,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796652533780,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.83,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.52,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 16.01,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 33.14,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 44.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 910,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796742172878,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.87,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.72,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.94,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 32.61,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 44.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 842,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796836817455,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.71,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.16,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 8.23,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 16.67,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 44.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 775,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1796928824257,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.11,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 6.4,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.11,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 22.62,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 44.1,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 841,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797101210171,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.23,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 6.87,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.48,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 21.34,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 45.2,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 801,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797185981674,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.73,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.19,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 8.23,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 16.67,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 45.2,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 777,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797278259696,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.83,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.51,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.18,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 30.99,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 45.2,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 952,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797378981208,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.62,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 14,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 23.57,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 50.76,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 45.2,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 996,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797433752971,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.3,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 12.64,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 22.86,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 47.05,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 974,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797502954852,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.7,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.09,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 8.08,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 16.18,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 772,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797588777982,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.87,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.66,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 16.25,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 34.34,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 909,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797673439237,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.21,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 6.77,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.69,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 21.7,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 785,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797760889432,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.47,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 7.21,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 12.69,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 25.99,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 882,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797851421961,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.77,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.36,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 8.45,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 17.09,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 788,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.8,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1797936669950,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.04,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.91,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 10.64,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 21.19,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 891,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798022354828,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.16,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 6.62,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.21,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 22.67,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 787,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.3,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798109833376,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 1.69,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 5.04,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 8.03,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 16.26,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 767,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798197025730,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.86,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.6,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.24,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 31.63,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 875,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798281497612,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.84,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.49,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.13,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 30.78,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 830,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798369044062,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.31,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 6.75,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 12.52,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 25.61,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 906,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798460418173,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 4.83,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 15.4,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 25.93,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 55.42,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 1014,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798544176992,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.21,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 6.91,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 11.01,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 22.79,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 799,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 4.1,
            "unit": "MB"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "name": "Michael Tarassov",
            "username": "moveeeax",
            "email": "michael@tarassov.me"
          },
          "committer": {
            "name": "GitHub",
            "username": "web-flow",
            "email": "noreply@github.com"
          },
          "id": "e5c4f0ffb41a26c18ab80b4e28875b812006ad4f",
          "message": "ci(release): install Trivy from GitHub releases, get.trivy.dev is down (#70)",
          "timestamp": "2026-11-04T08:17:39Z",
          "url": "https://github.com/moveeeax/cpp-rapid-rest-template/commit/e5c4f0ffb41a26c18ab80b4e28875b812006ad4f"
        },
        "date": 1798629666480,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "healthz p50",
            "value": 2.88,
            "unit": "ms"
          },
          {
            "name": "healthz p99",
            "value": 8.71,
            "unit": "ms"
          },
          {
            "name": "jobs p50",
            "value": 15.32,
            "unit": "ms"
          },
          {
            "name": "jobs p99",
            "value": 34.06,
            "unit": "ms"
          },
          {
            "name": "runtime image size",
            "value": 41.8,
            "unit": "MB"
          },
          {
            "name": "cold start to /ready",
            "value": 1127,
            "unit": "ms"
          },
          {
            "name": "idle RSS",
            "value": 3.9,
            "unit": "MB"
          }
        ]
      }
    ]
  }
}