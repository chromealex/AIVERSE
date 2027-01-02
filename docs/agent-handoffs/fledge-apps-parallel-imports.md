# Standalone target dependencies during module tests

Implementation fea412edaf.

A concurrent module test placed a temporary test_process_*.fdg in the
engine import root. The CMake standalone builder captured it in DEPENDS
and Make stopped after successful code generation when the temporary file
was gone. No tracked module uses that prefix. Extend the existing module
test exclusions in both stage_sources and the target input list.
The actor probe rebuilt and linked successfully after reconfiguration.
The staging suite includes the transient filename case.
Progress 31.3% switched and 57.5% written.
