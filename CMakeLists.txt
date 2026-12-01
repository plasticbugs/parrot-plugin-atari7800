# Atari 7800: Plays Atari 7800 games on the ColecoVision.
#
#   cmake -B build -G Ninja -DPICO_SDK_PATH=$HOME/pico-sdk
#   ninja -C build                     -> build/A7800.CVP
#
# and copy the .CVP into the card's /PLUGINS folder (docs/getting-started.md).
# Made by tools/new-plugin.py.
cmake_minimum_required(VERSION 3.13)
include(cmake/parrotcart.cmake)
project(atari_7800 C CXX ASM)
parrotcart_init()

# The same source makes the same file, whenever and wherever it's built (your
# Mac today, GitHub's release build tomorrow): __DATE__ and __TIME__ come from
# SOURCE_DATE_EPOCH, fixed here (2026-11-29).
set(BUILD_EPOCH 1795910400)
set(CMAKE_C_COMPILER_LAUNCHER ${CMAKE_COMMAND} -E env SOURCE_DATE_EPOCH=${BUILD_EPOCH})
set(CMAKE_CXX_COMPILER_LAUNCHER ${CMAKE_COMMAND} -E env SOURCE_DATE_EPOCH=${BUILD_EPOCH})

add_executable(atari_7800 src/main.c src/a78board.c src/m6502part.c src/a78cart.c src/a78cv.c src/a78snd.c
               ${PARROTCART_DIR}/lib/scalen/scalen.c ${PARROTCART_DIR}/lib/arcade/arcscreen.c
               ${PARROTCART_DIR}/lib/arcade/arclist.c)
target_include_directories(atari_7800 PRIVATE src)
# the 7800 itself, and the picture's loops, at full speed (docs: porting.md, "RAM");
# the 6502's rare partial instructions and the start small
set_source_files_properties(src/a78board.c PROPERTIES COMPILE_OPTIONS "-O2;-fno-data-sections")
set_source_files_properties(src/a78cv.c ${PARROTCART_DIR}/lib/scalen/scalen.c
                            ${PARROTCART_DIR}/lib/arcade/arcscreen.c
                            PROPERTIES COMPILE_OPTIONS "-O3;-fno-data-sections")
set_source_files_properties(src/m6502part.c src/a78cart.c PROPERTIES COMPILE_OPTIONS "-Os")
parrotcart_frames(atari_7800 CONTROLLER2)   # a whole picture every TV frame: the frame kernel,
                                  # reading the console's controller 2 too (cvf_input2)

# The features (docs/features.md). Each one links its code, sets up the
# USB port with only what it needs, and puts its flag in the .CVP's USES:
#   PADS KEYBOARD MOUSE MIDI_IN   the USB port as a host, through a powered hub
#   MIDI_OUT                      the USB port as a MIDI device, on a computer
#   PSRAM                         the 8 MB PSRAM
#   CARD                          the card: files and saves (a plugin with
#                                 OPENS needs it to read its file)
# To add one later, add its word here and its code to src/main.c.
cvcart_features(atari_7800 PADS CARD)

# The USB host (core 0 only) built for size: at the plugin's -O3 it no longer
# fits the RAM the 7800's buffers leave. The pads' 1 ms polling doesn't need
# the speed.
file(GLOB_RECURSE A7800_USB_SOURCES ${PARROTCART_SDK}/sdk/tinyusb/src/*.c)
set_source_files_properties(${A7800_USB_SOURCES} ${PARROTCART_SDK}/sdk/cvpad.c ${PARROTCART_SDK}/sdk/hidpad.c
                            ${PARROTCART_SDK}/sdk/swpro.c ${PARROTCART_SDK}/sdk/xinput.c
                            PROPERTIES COMPILE_OPTIONS "-Os")

# 200 MHz (sdk/firmware/revc/sdk/CLOCK.md): the 7800 and its picture need a
# third more time than 150 gives. -DA7800_CLOCK=150 builds one to compare.
set(A7800_CLOCK 200 CACHE STRING "the cart's clock for this plugin, 150 or 200 MHz")

# The plugin (docs/plugin-rules.md): the ID is yours for good; the version
# is the release's tag without its v.
cvcart_plugin(atari_7800 ID parrotcart.atari7800 NAME "Atari 7800" VERSION 0.1.3 BY "Parrot Cart"
              ICON src/icon.txt README README.md FILE A7800.CVP
              HOME /A7800 OPENS .a78 FILE_ICON src/file_icon.txt
              CLOCK ${A7800_CLOCK})
