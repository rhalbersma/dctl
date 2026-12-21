# CLAUDE.md

## CI queue

One steward session opens, drives and merges every pull request across cpp-ci, xstd-misc, xstd-ints, xstd-bits,
ludi-geom, ludi-tree, dctl and egdb-draughts, which share one account's runners. **Workers never open a pull
request.** The queue is the pinned [CI queue](https://github.com/rhalbersma/cpp-ci/issues/142) issue in cpp-ci: its
table is the single source of truth, and its body names the steward session. Where any other text in this file or a
skill tells you to open or merge a pull request, this section governs instead.

To enqueue a branch:

1. Get `tools/ci-local.sh` green, the full run and not `--quick`. In a repository without that script, run its own
   local tests instead.
2. Push the branch. A branch with no pull request runs no CI.
3. Comment on the queue issue with: repo, branch, head sha, your session id, `ci-local full: green`, and any
   dependency, such as `needs xstd-ints v0.6.0 tagged`.
4. Wake the steward with `send_message`.

The steward merges `main` into the branch, opens the pull request and squash-merges it on green. A real failure comes
back to you with the failing job, a log excerpt and a diagnosis. Fix it, get the full local run green again, push, and
re-enqueue.
