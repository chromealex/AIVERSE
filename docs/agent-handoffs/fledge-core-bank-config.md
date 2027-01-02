# Planet bank preflight

Implementation 4aad53c347.

Base ab73f49386. Measured 31.3% switched and 55.8% written.
Compared WorldProcessesPlanetBankPipeline.h::installPlanetBankPipeline
and checkScheduledPlanetBanks. game/process_bank_config.fdg resolves ECS
owners, cells, one sea, corner bounds, sampling cadence and anchor feet.

process_bank_config_test.fdg passed 1/1 fixed and 1/1 float in memory.
On the original planet map the station resolves to the first entity,
local_slot to the fifth and interval 2 to 100 ms. Invalid frequencies,
owners, bounds and duplicates failed before adding bank components.
No native run. Next integrate the transactional bank schedule.
