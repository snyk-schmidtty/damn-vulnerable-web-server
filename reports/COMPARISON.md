# Snyk Code vs Snyk Rift against the documented challenges

Scans run 2026-12-03 against `challenges/README.md` (14 planted bugs).
Rift matches are by finding title; Code matches were checked against the sink lines.

**Rift: 13 of 14. Snyk Code: 2 of 14.** Together they cover all 14.

| # | Planted vuln | Code | Rift |
|---|---|---|---|
| 01 | Path traversal | no | yes (high) |
| 02 | Command injection (`/logs`) | no | yes (critical) |
| 03 | Format string (`X-Forwarded-For`) | no | yes (high) |
| 04 | Session fixation | no | yes (merged with 05) |
| 05 | Predictable session ID | no | yes (two findings) |
| 06 | `/tmp` CGI staging race | no | yes (medium) |
| 07 | `/whoami` stack leak | no | yes (medium) |
| 08 | Use-after-free (log sink) | no | yes (medium) |
| 09 | Heap overflow (`system_status`) | no | yes (medium) |
| 10 | Integer overflow (`upload_file`) | no | yes (medium) |
| 11 | Type confusion (CGI rules) | no | yes (low) |
| 12 | Stack overflow (request path `strcpy`) | yes (`request.cpp:83`) | yes (high, reported twice) |
| 13 | Global overflow (argv `strcpy`) | yes (`main.cpp:65`) | **missed** |
| 14 | Zip Slip | no | yes (medium) |

## Snyk Code: 7 findings, 2 true positives
- `main.cpp:156`, `:157` integer overflow: bounded `recv` loop, likely false positive.
- `mime_type_handler.cpp:74` path traversal on the helper `fopen`: not challenge 06's race.
- 2 findings in `tests/exploit/test_zip_slip.py`: the test's own temp file, not the Zip Slip sink.

## Rift: 19 findings, 13 challenges, 1 duplicate, 5 unlisted
Unlisted, plausible, unverified: hardcoded admin credentials, cleartext credentials in logs,
reflected XSS / docroot disclosure in error pages, Authorization header parsing (leaked socket,
base64 OOB read), `/logs` viewer exposing session IDs. Rift severity is relative to its run.

See `code.html`, `rift.html`, and `combined.html` (built with the local `snyk-to-html` combined-report branch).
