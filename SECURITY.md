# Security policy

The emulator is a **test and development tool**. It is not hardened for exposure to untrusted networks.
Run it on a lab network or on localhost, not on the internet.

That said, security bugs still matter: the code is meant to be a reference that others build on.

## Reporting a vulnerability

Please **do not open a public issue**. Use GitHub's
[private vulnerability reporting](https://docs.github.com/en/code-security/security-advisories/guidance-on-reporting-and-writing-information-about-vulnerabilities/privately-reporting-a-security-vulnerability)
on this repository instead.

Include a description, the steps to reproduce, and the version or commit affected. You should get an
answer within 14 days.

## Supported versions

Until `1.0`, only the latest commit on `main` receives fixes.
