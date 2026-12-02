# Repository instructions

## Architecture and verification

Read [ARCHITECTURE.md](ARCHITECTURE.md) before designing or substantially
changing classes, interfaces, inheritance, ownership, or dependencies.
Read [VERIFICATION.md](VERIFICATION.md) before implementing or modifying
behavior, creating tests, or evaluating correctness.

These repository-local documents are version-controlled guidance for
contributors and coding agents. Respect existing project conventions.

## Inheritance

Avoid multiple inheritance in new designs. Prefer a single base class for a
genuine is-a relationship and composition for independent capabilities. Document
and explain any necessary framework exception before implementation.

Avoid virtual inheritance unless an approved multiple-inheritance design needs
to share a base-class subobject. In particular, exception classes should inherit
normally from `std::runtime_error` unless that sharing is required.
