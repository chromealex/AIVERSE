# BW standalone sources and test discovery

Implementation de692f93ed.

The six implementation files now have their Fledge counterparts and the project binding. Native builds still call the original six. Their headers, module entry and generated bridge remain outside this list. The individual handoffs and fledge-apps-bw-controller.md describe the source comparisons, tests and remaining native gate. The earlier comparison in clients.md for decision kernels alone does not establish parity of the new host.

The test runner now uses the staged project decision modules for discovered BW units in both modes. All 14 new modules were found. Python runner checks passed 5/5. Full module_tests.py and native parity remain for the build window. Before recording the list 31.3% switched and 56.0% written.
