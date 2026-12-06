# Gothic Minimap

- Build and test using `scripts/build.ps1` on Windows. The plugin ABI is MSVC x86 and G2A only.
- Verify engine methods and signatures at the pinned SDK revision. Keep engine pointers on the game thread and never retain geometry pointers across world loads.
- Work on feature branches for major changes. Commit tested milestones locally, never push, and keep `main` buildable.
- Keep game files, build artifacts, machine-specific paths, logs, and generated map images out of Git. Deploy only project-owned files required by the plugin, including its DLL and Union menu scripts packaged in the project's VDF. Never replace the game's own files or edit its INIs for deployment.
- Distinguish engine-independent tests, PE/build checks, and actual in-game observations in documentation and reports.
