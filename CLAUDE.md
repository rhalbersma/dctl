# CLAUDE.md

<!-- cpp-ci: begin ci-queue -->
## CI queue

cpp-ci, xstd-misc, xstd-ints, xstd-bits, ludi-geom, ludi-tree, ludi-dctl and ludi-egdb share one account's runners.
A push to a pull request runs dozens of jobs, and pull requests whose CI runs side by side finish no sooner for it:
each waits longer for its first result, and every merge makes the others' runs stale. CI is therefore a queue, one
pull request long, and one steward session opens, drives and merges every pull request in it. **Workers never open a
pull request.** The queue is the pinned [CI queue](https://github.com/rhalbersma/cpp-ci/issues/142) issue in cpp-ci:
its table is the single source of truth, and its body names the steward session. Where any other text in this file or
a skill tells you to open or merge a pull request, this section governs instead.

- **A pull request is what merges or reverts as one.** Changes that touch the same files, or that are only tests or
  only documentation, go on one branch rather than one per issue.
- **Branch off `main`, and neither stack nor fan out.** The steward merges `main` into a branch when its turn comes,
  never rebasing, so its one run is against the `main` it will land on.
- **Push once per round.** Reproduce a failure and fix it locally, and enqueue again when everything passes: a push
  to an open pull request cancels the run before it, but not the jobs that already took their slots.

To enqueue a branch:

1. Get `tools/ci-local.sh` green, the full run and not `--quick`. In a repository without that script, run its own
   local tests instead.
2. Run `tools/enqueue.sh`, with `--depends` for what the entry waits on, such as `--depends "xstd-ints v0.6.0
   tagged"`. It refuses a `HEAD` the full run did not record as green, pushes the branch, which runs no CI by itself,
   and comments on the queue issue. Without the script, push the branch and comment there with the repo, branch,
   head sha, your session id, `ci-local full: green` and the dependency.
3. Wake the steward, which the script prints, with `send_message`: a comment alone wakes no session.

The steward merges `main` into the branch, opens the pull request as a draft and hands it to auto-merge, which
squash-merges it once the required checks pass; where a repository has no required checks yet, the steward merges it
by hand on green. A real failure comes back to you with the failing job, a log excerpt and a diagnosis. Fix it, get
the full local run green again, and re-enqueue.
<!-- cpp-ci: end ci-queue -->
