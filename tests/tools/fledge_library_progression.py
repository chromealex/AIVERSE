#!/usr/bin/env python3
"""Compare ProgressionConsumer.cpp and Fledge, including all three saved records."""
from fledge_library_vehicles import compare

if __name__ == "__main__":
    compare("ProgressionConsumer", "libraryProgressionConsumerExample", "library_progression", [
        {}, {"perks": {"offerChoices": 1, "offerRerolls": 2, "pickupLandingTicks": 7, "summonCharges": 3}},
        {"perks": {"pickupAttractSpeedMilli": 100, "pickupGrabRadiusMilli": 0}},
        {"perks": {"summonChargeRechargeTicks": 10, "summonCharges": 0}},
        {"perks": {"pickupMaxSpeedMilli": 1000001}},
        {"perks": {"pickupLifetimeTicks": 1, "pickupLandingTicks": 7}},
        {"perks": {"pickupAttractSpeedMilli": 1000, "pickupMaxSpeedMilli": 999}},
        {"perks": {"pickupRadiusMilli": 100000001}},
        {"perks": {"xpGrowthPerLevel": 5, "summonChargeRechargeTicks": 10, "summonCharges": 1}},
    ])
