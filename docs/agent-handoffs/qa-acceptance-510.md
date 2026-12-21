# 5.1.0 verification batch

Baseline 773b14710f9c5ed8d7ec6a7343a35e13c756c2af. Strict check of
54 manifests produced 102 findings. Six passed, 47 had stale evidence.
Eight planned roadmap items still need a scope decision.

Local QA tree 1bb9b11abdf50039aba65115883ce0e9cb550cc6 combines the
reports in qa-ledger-510.md, web-startup-510.md and network-510-recheck.md.
The first combined check passed four of five refreshed manifests.
The replica-mirrors report referenced a valid local commit missing from
the squash history. Tested source 5619950b7d001a6b958e5cbb2e49a496231a20bb
differs from baseline only in the wave eleven manifest, evidence and
handoff. Preserve the source branch when publishing these records.
Repeat strict validation after collecting the remaining reports.
This batch does not authorize publication or certify hardware checks.
