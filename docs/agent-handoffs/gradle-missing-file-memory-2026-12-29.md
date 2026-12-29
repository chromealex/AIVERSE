# Plugins (Android SDKs) red for hours: Gradle remembers missing files

Every run since 2026-12-28 19:55 UTC failed with "Could not find pay-11.2.0.aar (ru.rustore.sdk:pay:11.2.0)", in all branches.
Gradle remembers for 24 hours that a repository had no such file and fails without asking again. The CI job restores the Gradle
home of the run before it, so one short fault of the server lasts a day.

Reproduced with Gradle 8.10.2 and a local Maven server: after a missing file is put back, the next build fails and sends no request at all.

`.github/scripts/retry-maven.py` now drops Gradle's repository metadata once after such a failure and builds again without the old daemon.
Downloaded files stay. A file that is really missing still fails the job.

Checked: `.github/scripts/test-retry-maven.py` 12 cases; the local reproduction passes through the script.
NOT RUN when this was written: the CI job itself, which shows whether RuStore's server serves the files again.
