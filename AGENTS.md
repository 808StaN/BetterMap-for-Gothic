# Gothic Minimap

- Build and test using `scripts/build.ps1` on Windows. The plugin ABI is MSVC x86 and G2A only.
- Verify engine methods and signatures at the pinned SDK revision. Keep engine pointers on the game thread and never retain geometry pointers across world loads.
- Work on feature branches for major changes. Commit tested milestones locally, never push, and keep `main` buildable.
- Keep game files, build artifacts, machine-specific paths, logs, and generated map images out of Git. Deploy only project-owned files required by the plugin, including its DLL and Union menu scripts packaged in the project's VDF. Never replace the game's own files or edit its INIs for deployment.
- Distinguish engine-independent tests, PE/build checks, and actual in-game observations in documentation and reports.

## graphify

The repository includes three Graphify outputs: `graphify-out/graph.json` for queries, `graphify-out/GRAPH_REPORT.md` for a readable overview, and `graphify-out/graph.html` for interactive viewing in a browser. Keep local Graphify caches and intermediate files out of Git.

When the user types `/graphify`, use the installed graphify skill or instructions before doing anything else.

Rules:
- When graphify-out/graph.json exists, run `graphify query "<question>"` before your first grep, search or source-file read for a codebase question, and put this rule in every subagent prompt that explores code. Read raw files only for lines the graph or an earlier read already located. Use `graphify path "<A>" "<B>"` for relationships and `graphify explain "<concept>"` for focused concepts. These return a scoped subgraph, usually much smaller than GRAPH_REPORT.md or raw grep output.
- If Graphify is not installed or the graph is missing, use ordinary source search.
- Dirty graphify-out/ files are expected after hooks or incremental updates; dirty graph files are not a reason to skip graphify. Only skip graphify if the task is about stale or incorrect graph output, or the user explicitly says not to use it.
- If graphify-out/wiki/index.md exists, use it for broad navigation instead of raw source browsing.
- Read graphify-out/GRAPH_REPORT.md only for broad architecture review or when query/path/explain do not surface enough context.
- After modifying code, run `graphify update .` to keep the graph current (AST-only, no API cost). When refreshing the checked-in graph, include the updated report and HTML in the same commit.
- A committed graphify-out/graph.json is rewritten whole on every build, so a large diff to it in a pull request is expected. Do not flag it as churn or suggest skipping the graph rebuild or its hooks.
