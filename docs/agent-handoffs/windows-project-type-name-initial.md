# Update Windows project file labels

PR 280, issue 252. Explorer identifies the project file type and the registering application.

Implementation paths: apps/editor/core/FileAssoc.cpp.

Combined native and platform verification is pending.

Source verification for https://github.com/chromealex/AIVERSE/pull/280 at 0049e5789. The author verified migration of an existing Studio registration on Windows 11. The Editor executable was not run.

No project or scene serialization changes. The registry migration is restricted by the existing open-command ownership check.
