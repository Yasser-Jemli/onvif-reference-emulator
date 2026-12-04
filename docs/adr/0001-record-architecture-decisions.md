# ADR-0001: Record architecture decisions

- **Status:** Accepted
- **Date:** 2026-12-04

## Context

This project will be read, reused, and extended by people who were not present when decisions were made:
community contributors, companies, and our future selves. The most common question about any design is
"why is it like this?".

## Decision

Every significant decision is recorded as a short Architecture Decision Record (ADR) in `docs/adr/`,
numbered in order and never deleted. A decision that changes is **superseded** by a new ADR, which keeps
the history.

"Significant" includes: adding a dependency, changing what a layer is responsible for, choosing how to
interpret an ambiguous part of the ONVIF specification, and changing the build or test strategy.

## Consequences

- The ADR is part of the pull request that implements the decision.
- Reviewers can push back on a decision before code depends on it.
