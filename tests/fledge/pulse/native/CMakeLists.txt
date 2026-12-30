# The two Stage 34 golden sources expose the same factory and state version.
option(NEMI_TEST_PULSE_V2 "Select the doubled Pulse logic for this test project" OFF)
set(pulse_dir "${CMAKE_CURRENT_LIST_DIR}/../../../livepatch/generated")
if(NEMI_TEST_PULSE_V2)
    string(APPEND pulse_dir "/v2")
endif()
nemi_native_module(ID pulse VERSION 1 ENTRY createPulseModule SOURCES "${pulse_dir}/PulseModule.cpp")
