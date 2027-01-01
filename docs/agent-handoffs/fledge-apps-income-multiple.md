# Multiple results through the compiled headless importer

Implementation e57d0124b8.

The revised Income fixture passes the player, resource and raw grant
through a file helper that first swaps two locals, then returns all three
arguments to game.give. Both the native Lua host and the deterministic
x86_64 Fledge runner produced the original reports for uncapped and
capped storage. The capped case must diverge at tick 21, the uncapped
case must remain equal for 42 ticks. The check also exercises the edited
source path independently of the compiled Income callback.
Progress 31.3% switched and 57.5% written.
