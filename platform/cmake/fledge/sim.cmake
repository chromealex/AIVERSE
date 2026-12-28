# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
nemi_fledge_test(heat engine/world/heat/HeatField.cpp)
nemi_fledge_test(soft_ground engine/world/ground/SoftGround.cpp engine/world/ground/SoftBody.cpp)
nemi_fledge_test(liquid engine/core/Fixed.cpp)
nemi_fledge_test(cloth engine/cloth/Cloth.cpp engine/core/Fixed.cpp)
nemi_fledge_test(rubble)
nemi_fledge_test(physis engine/core/Fixed.cpp engine/core/FixedMath.cpp)
nemi_fledge_test(streets engine/core/Fixed.cpp engine/core/FixedMath.cpp)
