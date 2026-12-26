# Standing decisions of the owner

- **Goal (2026-11-20):** source from which others can port the game to any platform, while the same tree rebuilds the
  retail executables byte for byte. This project does not write the port. See `docs/RECOMPILATION_SCOPE.md`.
- **Publishing:** completed, verified work is committed and published without asking again, only through
  `tools/fleet_integrator.py` (clean `main`, all hashes, lint, fast-forward, read back the SHA). No force pushes, no weaker checks.
- **Pull requests (2026-11-27):** an agent may merge open pull requests unless the owner says otherwise: a `--no-ff` merge, three region
  builds, `dtk shasum -c`, lint, then the publisher.
- **Imports (2026-10-26, permanent):** work from forks arrives through pull requests, not by copying. The one exception is
  `deltawave784`. Do not fetch another fork's refs to import from them. See `docs/SOURCE_IMPORT_POLICY.md`.
- **F-Zero AX** (`GFZJ8P`): evidence for file boundaries and names only. Never commit or copy its bytes or code.
- **Compiler workarounds:** `docs/ASM_POLICY.md` 3 to 3b. New ones need the owner's approval.
- **Lost code (2026-12-17):** marked stand-ins for functions that the retail link removed count as finished source and are reported apart.
