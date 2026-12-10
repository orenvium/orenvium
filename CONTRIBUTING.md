# Contributing to Orenvium

Thank you for your interest in Orenvium. Orenvium is an independent, open-source
Layer 1 blockchain derived from the Bitcoin Core codebase and built around the
RandomX proof-of-work algorithm. Contributions of all kinds — code, review,
testing, documentation and translations — are welcome.

## Ground rules

- Be respectful and constructive.
- Keep changes focused; one logical change per pull request.
- Preserve all upstream copyright and license notices (Bitcoin Core, RandomX).
- Never commit secrets (private keys, seeds, passwords, tokens). The founder
  private key is created offline and must never appear in this repository, in
  issues, or in CI.

## Building

See [the documentation](https://docs.orenvium.com) and the `doc/` directory for
platform build instructions. In short, Orenvium uses CMake:

```
cmake -B build
cmake --build build
```

RandomX (BSD, by tevador) is required for the proof-of-work engine.

## Development workflow

1. Fork the repository and create a topic branch.
2. Make your change with clear, descriptive, English commit messages.
3. Add or update tests. Consensus-affecting changes must include functional
   tests under `test/functional/` (see `feature_orenvium*.py`).
4. Run the test suite locally before opening a pull request.
5. Open a pull request describing the motivation and the change.

## Consensus changes

Consensus parameters (supply cap, reward schedule, halving interval, founder
allocation, proof-of-work algorithm) are deliberately conservative and are not
changed casually. Any proposal that touches consensus requires tests,
discussion, and — for mainnet — must wait for the independent audit gate.

## Commit messages

Use clear, professional English. Prefix with the area touched where helpful
(for example `consensus:`, `gui:`, `doc:`, `test:`). Do not add automated tool
or AI co-author signatures.

## License

By contributing, you agree that your contributions are licensed under the MIT
License, consistent with the rest of the project (see `LICENSE`).
