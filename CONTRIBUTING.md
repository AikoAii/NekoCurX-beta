# Contributing to NekoCurX

Thank you for your interest in NekoCurX. We aim to keep this project as a robust, small systems tool.

## Workflow
1. **Understand the problem**: Discuss issues before implementing complex features.
2. **Design the simplest solution**: Prioritize predictable and maintainable code.
3. **Submit a Pull Request**: Ensure all tests and warnings pass.

## Coding Rules
- **C++20**: Utilize `std::span`, `std::optional`, and `std::filesystem`.
- **Value Semantics**: Prefer composition and value types over raw ownership and deep inheritance.
- **No Overengineering**: Keep abstractions minimal and justified.
- **Const Correctness**: Use `const` by default.

## Documentation
Document the *intent*, the *why*, and the *trade-offs*. Do not repeat syntax in comments.
