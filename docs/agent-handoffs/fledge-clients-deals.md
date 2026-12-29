# fledge-clients, stage 27: deals at the doors of a city

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `city_deals.fdg` (`CityDeals.h`): the nearest door in reach, the title and the list of deals of a bank, a shop, a home, a business, a service.
- `GameClient::commerceDoor` and `commerceChoices` of `apps/client/ClientCommerce.cpp` collect what the simulation knows and ask it.

Results (Linux container, x64): `fledge_city_deals` compares 20 000 random doors with what the C++ made: titles, labels, operations, values and the
nearest door are the same.
