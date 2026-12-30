# Explicit BW module in project rules

Implementation 0a7011cd26.

BwAIModule.cpp registers bw_ai version 1 without setup or mutable state. A project may declare that module separately from the bw AI policy. The project_native binding preserves the id, config and archive record. It rejects nonempty state.

The bw installer test passed in both fixed and float, first with both real project bindings (empty state round trip), then with generic engine bindings (unknown module). No native run. Next verify native saves containing an explicit module. Progress 31.3% switched, 56.2% written.
