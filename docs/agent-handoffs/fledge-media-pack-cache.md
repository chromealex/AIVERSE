# Package lookup and file replacement

Implementation 539c4cd7a1.

Compared FileCopy.h, Packages.h and fledge/Packages.cpp. The standalone
template resolver now uses pack_cache.packages_home for the configured
root and the current and legacy user directories. Explicit template roots
still take priority. Only versions with a package manifest are candidates.

Both pack_cache tests passed in deterministic mode. They check home
precedence, version selection, a hard-linked destination, copying into
an existing tree, self-copy and recursive destinations. Linked destination
directories and cycles are rejected. Windows was not run.

Next, use the same file operations for native tool replacements.
The existing C++ headers are still included by native callers.
