cd @WORK@/sp; python3 parts.py; mkdir -p pp; N=@REPO@; FL="-std=c++20 -O3 -DNDEBUG -fno-fast-math -w"
(cd ..; g++ $FL -Dnemi=oldnemi -Ioldinc -Isp -I$N/libraries/include -c sp/p_old.cpp -o sp/pp/o.o & g++ $FL -I$N -Isp -I$N/libraries/include -c sp/p_new.cpp -o sp/pp/n.o & g++ -x c++ $FL -Isp -c sp/p_main.cc -o sp/pp/m.o & wait)
mv p_old.cpp p_new.cpp pp/; g++ pp/*.o new_impl.o o1.o o2.o fdg.o ../so/o_Json.o ../so/o_Fixed.o -lm -lpthread -o parts
