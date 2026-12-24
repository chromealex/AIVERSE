# Stack of web pages (issue 681)

Branch `claude/project-thread-xex32u`, code commit `d43cd8c7fb`, pull request 688 to `5.2.0`.

**Cause.** Emscripten gives a page 64 KB of stack. A WebGL2 frame with PRISMA needs about 80 KB (measured in the issue), so it wrote over globals.
**Change.** `CMakeLists.txt`: `aiverse_runtime` links with `-sSTACK_SIZE=4MB`. The option of `aiverse_renderbench` with the same value was removed. Demo pages link through `demos/shared/link.sh` with 2 MB and are unchanged.

**Checked.** Configured with Emscripten 6.0.13: the link line of `aiverse_client` has `STACK_SIZE=4MB` once.
**NOT RUN.** The client with `-sSTACK_OVERFLOW_CHECK=2` after the change; the reporter ran the same value on v5.1.0 without errors. Safari and phones.
**Next.** Read the web jobs of pull request 688.
