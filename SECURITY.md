# Security Policy

## Project status

Orenvium is currently a **public testnet**. Testnet coins carry no monetary
value. A value-bearing mainnet will not be launched until an independent
consensus and cryptography audit is complete and all mandatory security checks
have passed.

## Supported versions

Security fixes are provided for the latest released version. See the
[Releases](https://github.com/orenvium/orenvium/releases) page for the current
version. Pre-release and testnet builds are provided for evaluation only.

## Reporting a vulnerability

Please report security issues responsibly and privately. **Do not open a public
issue for a security vulnerability.**

- Email: `security@orenvium.org`
- Alternatively, use GitHub's private "Report a vulnerability" feature on this
  repository (Security → Advisories).

Please include a description of the issue, the affected component and version,
and steps to reproduce. We aim to acknowledge reports within a reasonable time
and will coordinate a fix and disclosure timeline with you.

## Scope

In scope: consensus and validation logic, the RandomX proof-of-work integration,
wallet handling, peer-to-peer networking, the node RPC surface, and the build and
release pipeline. The explorer, public read-only API and website are
conveniences and are not consensus authorities.

## Heritage

Orenvium is derived from the Bitcoin Core source code (MIT) and uses the RandomX
proof-of-work algorithm by tevador (BSD). Vulnerabilities inherited from upstream
should also be reported upstream where appropriate; we will track and apply
relevant fixes.
