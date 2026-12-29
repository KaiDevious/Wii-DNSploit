# Repository audit remediation — 2026-12-29

This note records the first remediation pass against the repository's main-branch audit. Work is isolated on `audit/remediation-2026-12`; main is not modified.

## Completed in this branch

- Corrected the DNS report CLI output to write a real trailing newline instead of the two-character escape sequence.
- Added a regression test that executes the CLI, validates the output JSON, and checks the final newline.
- Corrected the Worker HTTP ingress diagnostic hostname to the deployed `kssteele89.workers.dev` hostname.
- Removed the stale Pages workflow path from the str2hax workflow filters. The repository has no `.github/workflows/pages.yml`; Pages deployment is part of `str2hax-build.yml`.

## Confirmed safeguards retained

- The DNS resolver remains loopback-only and is not an unrestricted public resolver.
- The FAT32 formatter's `DNSA_FORMATTER_WRITE_ENABLED` remains `0`. Do not enable destructive writes based only on compilation or code review.
- USB formatting remains unavailable.
- The str2hax build artifact and Apache route test are not evidence of Wii hardware compatibility or exploit execution.
- No production Nintendo DNS hostname should be rewritten for a test. Use a controlled hostname and harmless marker page.

## Outstanding work

1. Run the full CI suite and the str2hax build workflow on this branch; inspect actual workflow results.
2. Add independent FAT32 geometry/metadata validation and a host-side test harness before any hardware write test.
3. Test the homebrew menu and read-only SD inspection on the physical Wii. The formatter preview is intentionally read-only; its action remains disabled while writes are locked.
4. Add resolver tests for malformed packets, configuration type errors, and actual TCP/UDP server behavior.
5. Review the remaining workflows for stale URLs, path filters, action pinning, and secrets exposure.
6. Verify the currently available VPS deployment and run a controlled-host marker test from the Wii only after the host configuration is reviewed.
7. Keep the upstream str2hax source and GPL notices intact; any downstream modifications must remain documented.

## Evidence labels

- **Source-reviewed:** behavior inferred from repository code.
- **CI-verified:** behavior demonstrated by a successful GitHub Actions run.
- **Server-verified:** HTTP behavior observed against a named host.
- **Wii-verified:** behavior observed on the physical console.
- **Exploit-verified:** successful exploit execution on the target hardware.

Do not promote a claim from one evidence level to another without new evidence.
