# Contributing

Thank you for your interest in the ONVIF reference emulator. This guide explains how work flows through the
repository.

## Before you start

- Read the [architecture](docs/ARCHITECTURE.md) and the [coding style](docs/CODING_STYLE.md).
- Check the [roadmap](docs/ROADMAP.md) and the [conformance matrix](docs/conformance/profile-t.md) to see
  what is planned.
- For anything larger than a small fix, open an issue first, so the approach can be agreed on before you
  write code.

## How a feature is implemented

The project moves **one ONVIF service, one feature at a time**:

1. **Read the spec.** Find the operation in the service specification and in its WSDL
   (`third_party/onvif-specs/wsdl/...`), and its requirement level in the profile specification.
2. **Document.** Add or update the service page in `docs/services/` and the conformance matrix row.
3. **Test.** Write unit tests for the normal case and for every fault the spec requires.
4. **Implement.** Make the tests pass.
5. **Integration test.** Add a pytest/zeep test in `tests/integration/` that calls the operation the way a
   real client would.
6. **Pull request.** One feature per pull request. Small pull requests are reviewed faster.

## Branches and commits

- `main` is protected. All changes go through pull requests.
- Name branches by type: `feat/device-get-users`, `fix/digest-nonce-reuse`, `docs/media2-page`.
- Use [Conventional Commits](https://www.conventionalcommits.org/):

  ```
  feat(device): implement GetUsers and CreateUsers
  fix(soap): match body element by namespace, not prefix
  docs(adr): record choice of libxml2
  test(events): cover pull-point timeout
  ```

  Common types: `feat`, `fix`, `docs`, `test`, `refactor`, `build`, `ci`, `chore`.
  The scope is the layer or service: `soap`, `device`, `media2`, `events`, `streaming`, ...

- Sign off every commit (`git commit -s`). This certifies the
  [Developer Certificate of Origin](https://developercertificate.org/): you wrote the change, or have the
  right to submit it under the project licence.

## Pull request checklist

- [ ] CI is green: format check, GCC and Clang builds (warnings are errors), tests, sanitizers
- [ ] Code formatted with `tools/format.sh`
- [ ] New behaviour has unit tests, and integration tests where it is client-visible
- [ ] Spec references are cited in code comments for non-obvious behaviour
- [ ] Docs updated: service page, conformance matrix, ADR if a design decision was made
- [ ] No new dependency without an ADR (check its licence: it must be compatible with Apache-2.0)

## Architecture decisions

Significant decisions (a new dependency, a change to a layer's responsibility, a protocol interpretation)
are recorded as an [ADR](docs/adr/). Copy `docs/adr/0000-template.md`, take the next number, and include
it in the pull request that implements the decision.

## Reporting bugs

Please include the emulator version, your OS, the client you used, and if possible the SOAP request and
response or a packet capture. For interoperability bugs, quote the spec section you believe is violated.

Security issues: see [SECURITY.md](SECURITY.md). Do not open a public issue.
