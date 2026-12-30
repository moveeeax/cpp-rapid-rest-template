`platform/db/Database.hpp` is split: `Transaction.hpp` (tracing proxy and test seam), `Pool.{hpp,cpp}`, and the non-template bodies in `Database.cpp`. Includers need no change.
