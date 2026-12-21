# Wii DNS observation matrix

Use this matrix to keep captures reproducible. Run only on a Wii and network you are authorized to test. Do not change DNS answers or block domains during baseline collection.

## Test sequence

| ID | Console state / action | Capture label | Repeat | Purpose |
|---|---|---|---:|---|
| W01 | System Menu idle; no buttons pressed | `system-menu-idle` | 3 | Establish background DNS baseline |
| W02 | Open Wii Internet Channel, if installed; wait at its start page | `internet-channel-start` | 3 | Isolate channel startup lookups |
| W03 | Internet Channel; navigate to one ordinary HTTPS website | `internet-channel-site` | 3 | Observe DNS changes associated with navigation |
| W04 | Return to System Menu and wait | `system-menu-return` | 3 | Identify persistent or shutdown-related traffic |

If the Internet Channel is not installed or cannot start, mark W02–W04 as **not run**; do not infer what their traffic would have been. Keep other channels and services closed during each sample.

## Capture discipline

1. Use the same router/resolver log source for every sample.
2. Keep each sample the same duration (suggested: 2 minutes idle, then 2 minutes after the action).
3. Record the Wii state, action, start/end time, duration, result, and repeat number.
4. Save raw logs privately. Redact public IPs and unrelated household device names before sharing.
5. Generate one JSON report per sample with `tools/dns_fingerprint.py`.
6. Compare each action report against the idle report using `tools/compare_dns_reports.py`.
7. Repeat any apparent difference. Treat a result as a candidate observation only if it recurs.

## Interpretation rules

- A queried hostname is not proof of an exploit, vulnerability, or code execution.
- A DNS lookup may be caused by telemetry, time checks, content delivery, certificate infrastructure, or unrelated background activity.
- A missing query may be due to caching, timing, or a failed capture.
- DNS logs cannot show URL paths, HTTP response bodies, TLS contents, or browser memory behavior.
- Do not redirect or block a domain based on one capture. Preserve a known-good network configuration so the Wii can be returned to normal operation.

## Result log template

Copy this section for each capture:

- **Test ID:**
- **Date/time and timezone:**
- **System Menu version:**
- **Channel/service state:**
- **Action performed:**
- **Capture duration:**
- **Repeat number:**
- **Observed result:**
- **Report filename:**
- **Notes / anomalies:**
