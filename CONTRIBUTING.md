# Contributing

This repository holds finished coursework: the sources of the Message Passing Component (MPC), a team project of the course Qualitätsgesteuerter Entwurf komplexer Softwaresysteme at TH Köln. It is not developed further and takes no feature contributions.

## Reporting

- **Security matters** follow [`SECURITY.md`](SECURITY.md).
- **Factual corrections**, such as a broken link or an error in the documentation: the repository takes no issues, so write to me, naming the file, the location and the proposed correction; the [Contact](https://mtorun0x7cd.com/contact) page of my website says how to reach me.

## Pull requests

The work is finished, and the repository takes no pull requests. The sources under `src/` stay as submitted, defects included; only the documentation and the metadata around them change.

## Checks

The Markdown lint of `docs.yml` runs locally with the same version and rules:

```bash
npx --yes markdownlint-cli2@0.25.0 "**/*.md"
```

The pre-commit hook scans the staged changes for secrets with the rules of `.gitleaks.toml`. Enable it once per clone; it requires the `gitleaks` command-line tool:

```bash
git config core.hooksPath .githooks
```

## Contact

Mert Torun, M.Sc.: <https://mtorun0x7cd.com/contact>
