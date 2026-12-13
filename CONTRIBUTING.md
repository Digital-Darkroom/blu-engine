# Contributing

## Introduction

Before anything make sure to have read the [README](./README.md) for instructions on building and an introduction to the project, the [TODO](./TODO.md) list and the documentation found at [Documentation](https://bluengine.digitaldarkroom.app/html/).

## Coding style

We use a unified C/C++ code style via [.clang-format](./.clang-format).
- Formatting rules are found in [.clang-format](./.clang-format).
- Most modern IDE's automatically pick up on the format file.
- Run your IDEs auto format or use `clang-format -i` before committing.

## Pull request guidelines

- Keep pull requests small to make them easier to review.
- Document code properly, try to minimize inline comments and add Doxygen comments with `/** ... */`.
- Test changes made for all supported configurations, instructions are found in [README](./README.md#how-to-build).
- Only refactor code related to your changes.
- Follow subsystem boundaries, don't mix unrelated changes.
- If your PR completes or changes a TODO item, update [TODO](./TODO.md) accordingly.
- If your PR affects anything in [README](./README.md) update the readme accordingly.

## Licensing

By submitting code to this repository, you agree that your contribution is licensed under the project's [BSD-3-Clause](./LICENSE.txt) license and may be included in future commericial or proprietary versions of the project in accordance with that license. You must ensure all code you submit is your own work.

## AI generated code

**AI-generated/assisted code is allowed under the following conditions:**
- All AI code must be manually reviewed by a human.
- The contributor must verify that all code is compatible with [license requirements](#licensing).
- AI code must follow all project rules, including [code style](#coding-style), and [PR guidelines](#pull-request-guidelines).
- Contributors are responsible for ensuring that AI code is original, safe, and correct.

## Before you start

**You must complete these steps before starting:**
- **Bug fixes:** Feel free to open a PR directly for a clear, isolated bug.
- **New features:** For new features open an issue first to discuss the change.
- Build the library, instructions are at [README](./README.md#how-to-build).
- Familiarize yourself with the documentation found at [Documentation](https://bluengine.digitaldarkroom.app/html/).
- Familiarize yourself with the TODO list found at [TODO](./TODO.md).
- Read over the codebase.
- Fork the repo and create a descriptive branch from `master`.