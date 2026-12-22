# Contributing

HLAE is a non commercial project that we maintain in our free time.  

That puts some constraints on new contributions.

## Priorities

- bug reports and PRs with fixes are preferred over new features
- avoid supporting new games (this would drastically increase workload to address breakages)
- avoid big complicated features, especially those depending on a lot of fragile reverse enginering or which require a lot of maintenance

## Submitting issues / PRs

Please first check open and closed issues before opening a new one.

If you would like to submit a PR with a new feature, it's preferable to first have a discussion with the HLAE team, e.g. on Discord or by opening an issue.

You might be asked to GIT-rebase your PR after addressing review comments.

## Quality

- test the code yourself to make sure it works as expected and builds
- avoid breaking existing code, unless you can give a good reason

## Coding style

- try to follow the existing coding style (except where it's already bad)
- avoid auto-formating files, unless you see a related config

## Scope

- try to keep the PR focused on a single fix or feature
- avoid cosmetic changes to unrelated files

## AI-assisted work

You are expected to:
- review and understand the implications of the AI generated code; do not send non-draft PR until you have checked the AI generated code
- remove / reduce unneccessairy verbosity from code, comments and commits
- try to keep it simple, we don't like fighthing the complexity dragon, see https://grugbrain.dev/ for insipiration
- disclose notable AI usage with a *generic* `AI-assisted` trailer in the commit message (do not credit specific AI services etc.)

Try to exclude or minimize AI usage when communicating (e.g. creating new a issue), unless that provides a useful insight. We prefer speaking to humans, not robots.
