add_test(NAME algol-besm6 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/algol-besm6)
add_test(NAME algol-gdr COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/algol-gdr)
add_test(NAME autocode-itm COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/autocode-itm)
add_test(NAME bemsh-ms COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/bemsh-ms)
add_test(NAME stdin-eof
    COMMAND Python3::Interpreter
        ${CMAKE_SOURCE_DIR}/tests/stdin-eof.py
        $<TARGET_FILE:dispak>
        ${CMAKE_BINARY_DIR}/dispak
        ${CMAKE_SOURCE_DIR}/tests/bemsh-ms/bemsh.b6)
add_test(NAME bemsh-standalone COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/bemsh-standalone)
add_test(NAME e63-time COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/e63-time)
add_test(NAME arfa-e63 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/arfa-e63)
add_test(NAME arfa-io COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/arfa-io)
add_test(NAME arfa-flag COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/arfa-flag)
add_test(NAME arfalib COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/arfalib)
add_test(NAME pascal-arfa COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pascal-arfa)
add_test(NAME dtran COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/dtran)
add_test(NAME edit COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/edit)
add_test(NAME forex COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/forex)
add_test(NAME fortran-dubna COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/fortran-dubna)
add_test(NAME fortran-gdr COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/fortran-gdr)
add_test(NAME ftn-tpk COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/ftn-tpk)
add_test(NAME librefer-2048 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/librefer-2048)
add_test(NAME librefer-2053 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/librefer-2053)
add_test(NAME librefer-2113 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/librefer-2113)
add_test(NAME librefer-2148 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/librefer-2148)
add_test(NAME librefer-2248 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/librefer-2248)
add_test(NAME madlen COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/madlen)
add_test(NAME monitor80 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/monitor80)
add_test(NAME pascal-monitor COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pascal-monitor)
add_test(NAME pascal-prettyprint COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pascal-prettyprint)
add_test(NAME pprog01 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog01)
add_test(NAME pprog02 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog02)
add_test(NAME pprog03 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog03)
add_test(NAME pprog04 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog04)
add_test(NAME pprog05 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog05)
add_test(NAME pprog06 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog06)
add_test(NAME pprog06-md COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog06-md)
add_test(NAME pprog07 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog07)
add_test(NAME pprog08 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog08)
add_test(NAME pprog09 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog09)
add_test(NAME pprog10 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/pprog10)
add_test(NAME punchtest COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/punchtest)
add_test(NAME serp-gens-ogl COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/serp-gens-ogl)
add_test(NAME serp-keys-2053 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/serp-keys-2053)
add_test(NAME serp-keys-2153 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/serp-keys-2153)
add_test(NAME serp-list-2113 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/serp-list-2113)
add_test(NAME serp-ogl-2113 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/serp-ogl-2113)
add_test(NAME serp-users-2053 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/serp-users-2053)
add_test(NAME serp-users-2153 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/serp-users-2153)
add_test(NAME sort COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/sort)
add_test(NAME sp4 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/sp4)
add_test(NAME stat COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/stat)
add_test(NAME whatis-4001 COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/whatis-4001)
add_test(NAME whetstone COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/whetstone)
add_test(NAME e64-repeat-symbol COMMAND Python3::Interpreter ../run-test.py WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/e64-repeat-symbol)

add_executable(input-cleanup-test
    ${CMAKE_SOURCE_DIR}/tests/input-cleanup.c
)
target_include_directories(input-cleanup-test PRIVATE
    ${CMAKE_SOURCE_DIR}/dispak
    ${CMAKE_BINARY_DIR}/dispak
)
add_test(NAME input-cleanup COMMAND input-cleanup-test)

# Object puncher: byte-exact check against the Dubna etalon.
add_executable(punch-object-test
    ${CMAKE_SOURCE_DIR}/tests/punch-object.c
    ${CMAKE_SOURCE_DIR}/dispak/punch-object.c
    ${CMAKE_SOURCE_DIR}/dispak/encoding.c
)
target_include_directories(punch-object-test PRIVATE
    ${CMAKE_SOURCE_DIR}/dispak
    ${CMAKE_BINARY_DIR}/dispak
)
add_test(NAME punch-object
    COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tests/punch-object.py
        $<TARGET_FILE:punch-object-test>
        ${CMAKE_SOURCE_DIR}/tests/punch-object/expect_stdarray.txt
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests/punch-object
)

# Overlay loader: mounting a Dubna-format static overlay as disk 060.
add_executable(overlay-mount-test
    ${CMAKE_SOURCE_DIR}/tests/overlay-mount.c
    ${CMAKE_SOURCE_DIR}/dispak/disk.c
)
target_include_directories(overlay-mount-test PRIVATE
    ${CMAKE_SOURCE_DIR}/dispak
    ${CMAKE_BINARY_DIR}/dispak
)
add_test(NAME overlay-mount
    COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tests/overlay-mount.py
        $<TARGET_FILE:overlay-mount-test>
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests
)

# ov2page converter: padded + marked page-padded output, remountable.
add_test(NAME overlay-convert
    COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tests/overlay-convert.py
        $<TARGET_FILE:ov2page>
        $<TARGET_FILE:overlay-mount-test>
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/tests
)

# RPG GP1/GP4 UK byte stream renderer.
add_executable(rpg-plotter-test
    ${CMAKE_SOURCE_DIR}/tests/rpg-plotter.c
    ${CMAKE_SOURCE_DIR}/dispak/plotter_bridge.cpp
    ${CMAKE_SOURCE_DIR}/dispak/plotter.cpp
)
target_include_directories(rpg-plotter-test PRIVATE
    ${CMAKE_SOURCE_DIR}/dispak
    ${CMAKE_BINARY_DIR}/dispak
)
add_test(NAME rpg-plotter
    COMMAND rpg-plotter-test
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/tests
)

# GP4 packed-frame conversion into shared RPG UK rendering.
add_executable(rpg-gp4-plotter-test
    ${CMAKE_SOURCE_DIR}/tests/rpg-gp4-plotter.c
    ${CMAKE_SOURCE_DIR}/dispak/plotter_bridge.cpp
    ${CMAKE_SOURCE_DIR}/dispak/plotter.cpp
)
target_include_directories(rpg-gp4-plotter-test PRIVATE
    ${CMAKE_SOURCE_DIR}/dispak
    ${CMAKE_BINARY_DIR}/dispak
)
add_test(NAME rpg-gp4-plotter
    COMMAND rpg-gp4-plotter-test
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/tests
)
