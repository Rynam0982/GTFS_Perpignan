## Repo-specific Copilot instructions

Brief: This C++ web API serves route/station data from a local SQLite GTFS-derived DB and uses the Crow HTTP microframework. Keep changes small, test with the `make` flow, and prefer modifying `src/` and `include/` modules rather than changing many global files.

- **Build / Run**:
  - Build dependencies: Crow is vendored under `Crow/` — follow [Crow/CMakeLists.txt](Crow/CMakeLists.txt) to build it if missing.
  - Typical build: run `make` at repo root (uses g++ with `-std=gnu++17`, links `-lsqlite3 -pthread`). See [makefile](makefile).
  - Quick single-file compile (used by developers): `make quick` compiles `src/main.cpp` directly.
  - Server runtime: binary `transport_api` listens on port 8080 (see `src/main.cpp`).

- **Key files & responsibilities**:
  - [src/main.cpp](src/main.cpp): HTTP routes (Crow). Serves `public/` files and JSON endpoints `/stations` and `/route`.
  - [src/database-handler.cpp](src/database-handler.cpp) and [include/database-handler.h](include/database-handler.h): DB access and station graph loading from `database/tras.db` (SQLite).
  - [src/graph.cpp](src/graph.cpp) and [include/graph.h](include/graph.h): Graph processing, path finding and the `GraphProcessor` helpers used by `/route`.
  - `public/`: static frontend assets (HTML/CSS/JS). Routes map to `./public/<file>`.
  - `database/tras.db`: the SQLite DB used at runtime. Tests and dev often rely on this file being present and populated.

- **Important conventions and patterns**:
  - Station IDs often have prefixes like `0:` and suffix digits (e.g. `0:CYampe1`). The code normalizes IDs via `extractBaseId()` in `database-handler.cpp` and merges 'sides' — preserve that logic when modifying station semantics.
  - `DatabaseHandler::loadStations()` returns an `unordered_map<string, Station>` where `Station.neighbors` entries use `{ligne, neighborId}` ordering in the merged map. Follow existing neighbor tuple shape when interacting with graph code.
  - Crow routes return `crow::json::wvalue` or `crow::response`; existing endpoints return JSON strings via `response(code, json.dump())`. Keep this pattern for compatibility with the frontend.
  - Static MIME mapping is implemented manually in `src/main.cpp` — extend only where necessary.

- **Build/test/debug tips for agents**:
  - To reproduce compile issues: run `make clean && make`; use `make quick` for fast iteration of `main.cpp` changes.
  - There is a commented test compile command in the `makefile` for `main_test.cpp` (linking `-lcurl -lsqlite3`) — use it as a starting point for test harnesses.
  - If modifying DB schema or queries, open `database/` CSVs (or the `gtfs` SQL source) to align SELECTs with `stops`, `stop_times`, `trips`, `routes` names used in `database-handler.cpp`.

- **Integration points / external dependencies**:
  - Crow (stored in `Crow/`) — required include path `-I./Crow/include` (makefile). Building Crow with its CMake flow is recommended for local dev.
  - SQLite (`-lsqlite3`) — DB access lives in `database/tras.db`.
  - pthreads (`-pthread`) — server runs multithreaded.

- **When editing code, prefer**:
  - Small, targeted changes to `src/` and `include/`; update `makefile` only if adding new top-level sources.
  - Preserving JSON shape returned by `/stations` and `/route` to avoid breaking the `public/` frontend.
  - Running the server and exercising endpoints locally (open `http://localhost:8080/`).

- **Examples to reference**:
  - Adding a new route: copy the pattern used in `src/main.cpp` (use `CROW_ROUTE(app, "/yourpath")` and return `crow::json::wvalue`).
  - Changing DB path: edit `DatabaseHandler dbHandler("database/tras.db")` in [src/main.cpp](src/main.cpp).

If anything here is unclear or you want the agent to prefer different edit/commit policies, tell me which sections to expand or correct.
